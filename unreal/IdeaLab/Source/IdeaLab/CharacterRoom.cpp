#include "CharacterRoom.h"
#include "Animation/AnimSequence.h"
#include "Animation/AnimSingleNodeInstance.h"
#include "Animation/Skeleton.h"
#include "Camera/CameraActor.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/SkeletalMesh.h"
#include "Engine/Texture2D.h"
#include "EngineUtils.h"
#include "Materials/MaterialInterface.h"
#include "Materials/Material.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SOverlay.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#if WITH_EDITOR
#include "Editor.h"
#include "Subsystems/AssetEditorSubsystem.h"
#endif

namespace
{
TSharedRef<STextBlock> Label(const FString& Text, int32 Size = 11, bool bWrap = true)
{
    return SNew(STextBlock).Text(FText::FromString(Text))
        .Font(FCoreStyle::GetDefaultFontStyle("Regular", Size))
        .ColorAndOpacity(FLinearColor(.91f, .92f, .94f)).AutoWrapText(bWrap)
        .WrappingPolicy(ETextWrappingPolicy::AllowPerCharacterWrapping);
}

TSharedRef<SButton> Button(const FString& Text, TFunction<void()> Action, bool bActive = false)
{
    const FLinearColor Tint = bActive ? FLinearColor(.18f,.44f,.45f) : FLinearColor(.18f,.2f,.23f);
    return SNew(SButton).ButtonColorAndOpacity(Tint).ContentPadding(FMargin(8,4))
        .OnClicked_Lambda([Action = MoveTemp(Action)]() { Action(); return FReply::Handled(); })
        [Label(Text, 11, Text.Len() > 28)];
}

FString ClipName(const ARoomSubject& Subject, int32 Index)
{
    if (Subject.ClipLabels.IsValidIndex(Index)) return Subject.ClipLabels[Index];
    return Subject.Clips[Index]->GetName();
}

FString AssetInfo(UObject* Asset)
{
    if (const auto* Mesh = Cast<USkeletalMesh>(Asset))
        return FString::Printf(TEXT("%d bones  |  %d material slots  |  %d LODs"),
            Mesh->GetRefSkeleton().GetNum(), Mesh->GetMaterials().Num(), Mesh->GetLODNum());
    if (const auto* Skeleton = Cast<USkeleton>(Asset))
    {
        TArray<FString> Names;
        for (const FMeshBoneInfo& Bone : Skeleton->GetReferenceSkeleton().GetRefBoneInfo())
            Names.Add(Bone.Name.ToString());
        return FString::Join(Names, TEXT(", "));
    }
    if (const auto* Clip = Cast<UAnimSequence>(Asset))
        return FString::Printf(TEXT("%.2f s  |  %d sampled keys"), Clip->GetPlayLength(), Clip->GetNumberOfSampledKeys());
    if (const auto* Texture = Cast<UTexture2D>(Asset))
        return FString::Printf(TEXT("%d × %d pixels"), Texture->GetSizeX(), Texture->GetSizeY());
    if (const auto* Material = Cast<UMaterialInterface>(Asset))
        return FString::Printf(TEXT("Parent material: %s"), *GetNameSafe(Material->GetMaterial()));
    return Asset->GetClass()->GetName();
}
}

void ARoomSubject::SelectClip(int32 Index)
{
    if (!Clips.IsValidIndex(Index) || !Clips[Index]) return;
    const bool bWasPlaying = GetSkeletalMeshComponent()->IsPlaying();
    SelectedClip = Index;
    GetSkeletalMeshComponent()->PlayAnimation(Clips[Index], LoopClips.IsValidIndex(Index) && LoopClips[Index]);
    if (!bWasPlaying) StopClip();
}

void ARoomSubject::PlayClip()
{
    if (auto* Instance = GetSkeletalMeshComponent()->GetSingleNodeInstance())
    {
        if (Instance->GetCurrentTime() >= Instance->GetLength() - KINDA_SMALL_NUMBER)
            Instance->SetPosition(0.f, false);
        Instance->SetPlaying(true);
    }
}

void ARoomSubject::StopClip()
{
    if (auto* Instance = GetSkeletalMeshComponent()->GetSingleNodeInstance())
    {
        Instance->SetPlaying(false);
        Instance->SetPosition(0.f, false);
    }
}

ARoomGameMode::ARoomGameMode()
{
    PlayerControllerClass = ARoomController::StaticClass();
    DefaultPawnClass = nullptr;
}

ARoomController::ARoomController()
{
    bAutoManageActiveCameraTarget = false;
    bShowMouseCursor = true;
}

void ARoomController::BeginPlay()
{
    Super::BeginPlay();
    if (!IsLocalController()) return;
    for (TActorIterator<ARoomSubject> It(GetWorld()); It; ++It)
    {
        Subjects.Add(*It);
        It->SelectClip(0);
        It->StopClip();
    }
    Subjects.Sort([](const ARoomSubject& A, const ARoomSubject& B) {
        return A.GetActorLocation().Y > B.GetActorLocation().Y;
    });
    RoomCamera = GetWorld()->SpawnActor<ACameraActor>();
    RoomCamera->GetCameraComponent()->FieldOfView = 48.f;
    SetViewTarget(RoomCamera);
    FInputModeGameAndUI Input;
    Input.SetHideCursorDuringCapture(false);
    SetInputMode(Input);
    SAssignNew(Panel,SBox);
    if (auto* Viewport = GetWorld()->GetGameViewport()) Viewport->AddViewportWidgetContent(Panel.ToSharedRef());
    Select(nullptr);
}

void ARoomController::EndPlay(const EEndPlayReason::Type Reason)
{
    if (Panel.IsValid())
        if (auto* Viewport = GetWorld()->GetGameViewport()) Viewport->RemoveViewportWidgetContent(Panel.ToSharedRef());
    Panel.Reset();
    Super::EndPlay(Reason);
}

void ARoomController::Select(ARoomSubject* Subject)
{
    Selected = Subject;
    Inspected = nullptr;
    bInspect = false;
    AssetScrollOffset = 0.f;
    Azimuth = Subject ? 17 : 0;
    Elevation = Subject ? 9 : 7;
    Distance = Subject ? 430 : 1070;
    PositionCamera();
    BuildPanel();
}

void ARoomController::PositionCamera()
{
    if (!RoomCamera) return;
    FVector Pivot(0,0,100);
    if (Selected) Pivot = Selected->GetSkeletalMeshComponent()->Bounds.Origin;
    const FRotator Direction(Elevation, Azimuth, 0);
    const FRotator Look = (-Direction.Vector()).Rotation();
    // Leave the selected figure beside the left-hand control panel.
    if (Selected) Pivot -= FRotationMatrix(Look).GetUnitAxis(EAxis::Y) * Distance * .14;
    RoomCamera->SetActorLocationAndRotation(Pivot + Direction.Vector() * Distance, Look);
}

void ARoomController::PlayerTick(float DeltaTime)
{
    Super::PlayerTick(DeltaTime);
    if (!RoomCamera) return;
    if (Selected && bDisplayedPlaying != Selected->GetSkeletalMeshComponent()->IsPlaying()) BuildPanel();
    if (IsInputKeyDown(EKeys::RightMouseButton))
    {
        float X, Y;
        GetInputMouseDelta(X, Y);
        Azimuth -= X * .32;
        Elevation = FMath::Clamp(Elevation + Y * .32, -12., 82.);
        PositionCamera();
    }
    if (WasInputKeyJustPressed(EKeys::MouseScrollUp) || WasInputKeyJustPressed(EKeys::MouseScrollDown))
    {
        Distance = FMath::Clamp(Distance * (WasInputKeyJustPressed(EKeys::MouseScrollUp) ? .86 : 1.16), 95., 1600.);
        PositionCamera();
    }
}

void ARoomController::RoomSelect(const FString& Name)
{
    if (Name.Equals(TEXT("All"),ESearchCase::IgnoreCase)) { Select(nullptr); return; }
    for (ARoomSubject* Subject : Subjects)
        if (Subject->CharacterName.Equals(Name,ESearchCase::IgnoreCase)) { Select(Subject); return; }
}
void ARoomController::RoomClip(int32 Number)
{
    if (Selected) { Selected->SelectClip(Number - 1); BuildPanel(); }
}
void ARoomController::RoomPlay() { if (Selected) { Selected->PlayClip(); BuildPanel(); } }
void ARoomController::RoomStop() { if (Selected) { Selected->StopClip(); BuildPanel(); } }
void ARoomController::RoomInspect()
{
    if (Selected)
    {
        bInspect = !bInspect;
        Inspected = bInspect ? Selected->GetSkeletalMeshComponent()->GetSkeletalMeshAsset() : nullptr;
        BuildPanel();
    }
}
void ARoomController::RoomStatus()
{
    for (const ARoomSubject* S : Subjects)
    {
        auto* Mesh = S->GetSkeletalMeshComponent();
        UE_LOG(LogTemp,Display,TEXT("CharacterRoom %s clips=%d clip=%s playing=%d time=%.3f selected=%d inspector=%s"),
            *S->CharacterName,S->Clips.Num(),*GetNameSafe(Mesh->GetSingleNodeInstance() ? Mesh->GetSingleNodeInstance()->GetCurrentAsset() : nullptr),Mesh->IsPlaying(),
            Mesh->GetPosition(),S==Selected,*GetNameSafe(Inspected));
    }
}

void ARoomController::AddAssets(SVerticalBox& List)
{
    USkeletalMesh* Mesh = Selected->GetSkeletalMeshComponent()->GetSkeletalMeshAsset();
    if (!Mesh) return;
    auto Scroll = SNew(SScrollBox).OnUserScrolled_Lambda([this](float Offset){ AssetScrollOffset = Offset; });
    auto Add = [&](const FString& Kind, UObject* Asset)
    {
        if (!Asset) return;
        Scroll->AddSlot().Padding(0,1)[Button(Kind + TEXT("  ·  ") + Asset->GetName(),
            [this,Asset]() { Inspected=Asset; BuildPanel(); },Inspected==Asset)];
    };
    Add(TEXT("Mesh"),Mesh);
    Add(TEXT("Skeleton"),Mesh->GetSkeleton());
    for (UAnimSequence* Clip : Selected->Clips) Add(TEXT("Clip"),Clip);
    TArray<UTexture*> Textures;
    TSet<UMaterialInterface*> SeenMaterials;
    for (const auto& Slot : Mesh->GetMaterials())
    {
        auto* Material = Slot.MaterialInterface.Get();
        if (!Material || SeenMaterials.Contains(Material)) continue;
        SeenMaterials.Add(Material);
        Add(TEXT("Material"),Material);
        TArray<UTexture*> Used;
        Material->GetUsedTextures(Used);
        for (UTexture* Texture : Used)
            if (Texture && Texture->GetPathName().StartsWith(TEXT("/Game/"))) Textures.AddUnique(Texture);
    }
    for (UTexture* Texture : Textures) Add(TEXT("Texture"),Texture);
    Scroll->SetScrollOffset(AssetScrollOffset);
    List.AddSlot().AutoHeight().Padding(0,6,0,2)[SNew(SBox).MaxDesiredHeight(172)[Scroll]];
    if (Inspected)
    {
        List.AddSlot().AutoHeight().Padding(0,4)[Label(Inspected->GetPathName())];
        List.AddSlot().AutoHeight()[Label(AssetInfo(Inspected))];
        if (auto* Texture = Cast<UTexture2D>(Inspected))
        {
            TextureBrush.SetResourceObject(Texture);
            const FVector2D Dimensions(Texture->GetSizeX(), Texture->GetSizeY());
            const FVector2D Preview = Dimensions * (110.0 / FMath::Max(1.0, Dimensions.GetMax()));
            List.AddSlot().AutoHeight().HAlign(HAlign_Left).Padding(0,4)
                [SNew(SBox).WidthOverride(Preview.X).HeightOverride(Preview.Y)[SNew(SImage).Image(&TextureBrush)]];
        }
#if WITH_EDITOR
        if (GEditor && GetWorld()->WorldType==EWorldType::PIE)
            List.AddSlot().AutoHeight().HAlign(HAlign_Left).Padding(0,4)
                [Button(TEXT("Open asset editor"),[this]() {
                    GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(Inspected.Get());
                })];
#endif
    }
}

void ARoomController::BuildPanel()
{
    if (!Panel.IsValid()) return;
    auto Stack = SNew(SVerticalBox);
    auto Tabs = SNew(SHorizontalBox);
    Tabs->AddSlot().AutoWidth().Padding(1)[Button(TEXT("All"),[this](){Select(nullptr);},!Selected)];
    for (ARoomSubject* S : Subjects)
        Tabs->AddSlot().AutoWidth().Padding(1)[Button(S->CharacterName,[this,S](){Select(S);},Selected==S)];
    Stack->AddSlot().AutoHeight()[Tabs];
    if (Selected)
    {
        Stack->AddSlot().AutoHeight().Padding(1,8,0,3)[Label(TEXT("Animation"))];
        auto Clips = SNew(SHorizontalBox);
        for (int32 I=0; I<Selected->Clips.Num(); ++I)
            Clips->AddSlot().AutoWidth().Padding(1)[Button(ClipName(*Selected,I),[this,I](){RoomClip(I+1);},Selected->SelectedClip==I)];
        Stack->AddSlot().AutoHeight()[Clips];
        auto Actions = SNew(SHorizontalBox);
        const bool Playing = Selected->GetSkeletalMeshComponent()->IsPlaying();
        bDisplayedPlaying = Playing;
        Actions->AddSlot().AutoWidth().Padding(1)[Button(TEXT("Play"),[this](){RoomPlay();},Playing)];
        Actions->AddSlot().AutoWidth().Padding(1)[Button(TEXT("Stop"),[this](){RoomStop();},!Playing)];
        Actions->AddSlot().AutoWidth().Padding(1)[Button(TEXT("Assets"),[this](){RoomInspect();},bInspect)];
        Stack->AddSlot().AutoHeight().Padding(0,4)[Actions];
        if (bInspect) AddAssets(*Stack);
    }
    Stack->AddSlot().AutoHeight().Padding(2,5)[Label(TEXT("Right-drag to orbit   ·   Scroll to zoom"),9)];
    Panel->SetContent(SNew(SOverlay)
        + SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(14)
        [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
        .BorderBackgroundColor(FLinearColor(.021f,.027f,.034f,.94f)).Padding(9)
        [SNew(SBox).WidthOverride(295)[Stack]]]);
}

#pragma once

#include "Animation/SkeletalMeshActor.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerController.h"
#include "Styling/SlateBrush.h"
#include "CharacterRoom.generated.h"

class ACameraActor;
class UAnimSequence;
class SBox;
class SVerticalBox;

UCLASS()
class IDEALAB_API ARoomSubject : public ASkeletalMeshActor
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Category="Character Room")
    FString CharacterName;

    UPROPERTY(EditAnywhere, Category="Character Room")
    TArray<TObjectPtr<UAnimSequence>> Clips;

    UPROPERTY(EditAnywhere, Category="Character Room")
    TArray<FString> ClipLabels;

    UPROPERTY(EditAnywhere, Category="Character Room")
    TArray<bool> LoopClips;

    int32 SelectedClip = 0;
    void SelectClip(int32 Index);
    void PlayClip();
    void StopClip();
};

UCLASS()
class IDEALAB_API ARoomController : public APlayerController
{
    GENERATED_BODY()
public:
    ARoomController();
    virtual void BeginPlay() override;
    virtual void EndPlay(const EEndPlayReason::Type Reason) override;
    virtual void PlayerTick(float DeltaTime) override;
    UFUNCTION(Exec) void RoomSelect(const FString& Name);
    UFUNCTION(Exec) void RoomPlay();
    UFUNCTION(Exec) void RoomStop();
    UFUNCTION(Exec) void RoomClip(int32 Number);
    UFUNCTION(Exec) void RoomInspect();
    UFUNCTION(Exec) void RoomStatus();
private:
    UPROPERTY() TArray<TObjectPtr<ARoomSubject>> Subjects;
    UPROPERTY() TObjectPtr<ARoomSubject> Selected;
    UPROPERTY() TObjectPtr<ACameraActor> RoomCamera;
    UPROPERTY() TObjectPtr<UObject> Inspected;
    TSharedPtr<SBox> Panel;
    FSlateBrush TextureBrush;
    double Azimuth = 0, Elevation = 9, Distance = 800;
    bool bInspect = false;
    bool bDisplayedPlaying = false;
    float AssetScrollOffset = 0.f;
    void Select(ARoomSubject* Subject);
    void PositionCamera();
    void BuildPanel();
    void AddAssets(SVerticalBox& List);
};

UCLASS()
class IDEALAB_API ARoomGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ARoomGameMode();
};

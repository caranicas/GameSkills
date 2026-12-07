using UnrealBuildTool;

public class IdeaLab : ModuleRules
{
    public IdeaLab(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "SlateCore" });
        PrivateDependencyModuleNames.AddRange(new[] { "InputCore", "Niagara", "ProceduralMeshComponent", "Slate" });
        if (target.bBuildEditor)
            PrivateDependencyModuleNames.Add("UnrealEd");
    }
}

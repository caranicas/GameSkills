using UnrealBuildTool;

public class IdeaLabTarget : TargetRules
{
    public IdeaLabTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("IdeaLab");
    }
}

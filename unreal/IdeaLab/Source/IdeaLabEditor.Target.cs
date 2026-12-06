using UnrealBuildTool;

public class IdeaLabEditorTarget : TargetRules
{
    public IdeaLabEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("IdeaLab");
    }
}

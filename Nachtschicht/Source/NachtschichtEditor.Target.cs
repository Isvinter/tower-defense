using UnrealBuildTool;

public class NachtschichtEditorTarget : TargetRules
{
    public NachtschichtEditorTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Nachtschicht");
    }
}

using UnrealBuildTool;

public class NachtschichtTarget : TargetRules
{
    public NachtschichtTarget(TargetInfo target) : base(target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("Nachtschicht");
    }
}

using UnrealBuildTool;

public class Nachtschicht : ModuleRules
{
    public Nachtschicht(ReadOnlyTargetRules target) : base(target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        // Run the same ramp tests against packaged assets as in the editor.
        if (target.Type == TargetType.Game && target.Configuration == UnrealTargetConfiguration.Development)
        {
            bForceIncludeTestsFolder = true;
        }
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
        if (target.Configuration != UnrealTargetConfiguration.Shipping)
        {
            PrivateDependencyModuleNames.AddRange(new[] { "RenderCore", "RHI" });
        }
    }
}

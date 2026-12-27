using UnrealBuildTool;

public class RealitySpikeTarget : TargetRules
{
    public RealitySpikeTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.Latest;
        IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
        ExtraModuleNames.Add("RealitySpike");
    }
}

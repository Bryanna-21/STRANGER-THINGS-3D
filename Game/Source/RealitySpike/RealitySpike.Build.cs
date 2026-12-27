using System.IO;
using UnrealBuildTool;

public class RealitySpike : ModuleRules
{
    public RealitySpike(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
        // Engine-independent rules, shared with the tests that run in CI.
        PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "../../Core"));
    }
}

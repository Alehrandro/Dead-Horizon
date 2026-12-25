using UnrealBuildTool;

public class DeadHorizon : ModuleRules
{
    public DeadHorizon(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "AIModule",
            "GameplayTasks", "NavigationSystem"
        });
    }
}

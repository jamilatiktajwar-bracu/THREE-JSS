using UnrealBuildTool;
public class IslandAdventure : ModuleRules
{
    public IslandAdventure(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "ProceduralMeshComponent",
            "UMG", "Slate", "SlateCore"
        });
    }
}

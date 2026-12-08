using UnrealBuildTool;
using System.Collections.Generic;
public class IslandAdventureTarget : TargetRules
{
    public IslandAdventureTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("IslandAdventure");
    }
}
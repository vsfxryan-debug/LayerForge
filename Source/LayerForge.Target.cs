using UnrealBuildTool;
using System.Collections.Generic;

public class LayerForgeTarget : TargetRules
{
    public LayerForgeTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
        ExtraModuleNames.AddRange(new string[] { "LayerForge" });
    }
}
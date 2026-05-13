using UnrealBuildTool;

public class LayerForgeRuntime : ModuleRules
{
	public LayerForgeRuntime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"Json"
		});
		
		PrivateDependencyModuleNames.AddRange(new string[] {
		});
		
		PublicIncludePaths.AddRange(new string[] {
			"LayerForgeRuntime/Public"
		});
		
		PrivateIncludePaths.AddRange(new string[] {
			"LayerForgeRuntime/Private"
		});
		
		// Define the module export macro
		PublicDefinitions.Add("LAYERFORGERUNTIME_EXPORTS");
	}
}
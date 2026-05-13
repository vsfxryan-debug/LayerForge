using UnrealBuildTool;

public class LayerForgeEditor : ModuleRules
{
	public LayerForgeEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"Slate",
			"SlateCore",
			"InputCore",
			"Json",
			"UnrealEd",
			"AssetRegistry",
			"LayerForgeRuntime"
		});
		
		PrivateDependencyModuleNames.AddRange(new string[] {
		});
		
		PublicIncludePaths.AddRange(new string[] {
			"LayerForgeEditor/Public"
		});
		
		PrivateIncludePaths.AddRange(new string[] {
			"LayerForgeEditor/Private"
		});
		
		// Enable exceptions for better error handling
		bEnableExceptions = true;
	}
}
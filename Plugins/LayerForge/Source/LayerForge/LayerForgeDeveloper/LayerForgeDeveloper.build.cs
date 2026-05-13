using UnrealBuildTool;

public class LayerForgeDeveloper : ModuleRules
{
	public LayerForgeDeveloper(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"LayerForgeRuntime"
		});
		
		PrivateDependencyModuleNames.AddRange(new string[] {
		});
		
		PublicIncludePaths.AddRange(new string[] {
			"LayerForgeDeveloper/Public"
		});
		
		PrivateIncludePaths.AddRange(new string[] {
			"LayerForgeDeveloper/Private"
		});
	}
}
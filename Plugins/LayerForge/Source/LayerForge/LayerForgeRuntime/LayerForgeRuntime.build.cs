using UnrealBuildTool;
using System.IO;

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
		
		// Add Public include path and all subdirectories
		string PublicDir = Path.Combine(ModuleDirectory, "Public");
		PublicIncludePaths.Add(PublicDir);
		foreach (string dir in Directory.GetDirectories(PublicDir, "*", SearchOption.AllDirectories))
		{
			PublicIncludePaths.Add(dir);
		}
		
		// Add Private include path and all subdirectories
		string PrivateDir = Path.Combine(ModuleDirectory, "Private");
		PrivateIncludePaths.Add(PrivateDir);
		foreach (string dir in Directory.GetDirectories(PrivateDir, "*", SearchOption.AllDirectories))
		{
			PrivateIncludePaths.Add(dir);
		}
		
		// Define the module export macro
		PublicDefinitions.Add("LAYERFORGERUNTIME_EXPORTS");
	}
}
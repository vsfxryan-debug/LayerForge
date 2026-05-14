using UnrealBuildTool;
using System.IO;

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
			"EditorSubsystem",
			"LayerForgeRuntime"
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
		
		// Enable exceptions for better error handling
		bEnableExceptions = true;
	}
}
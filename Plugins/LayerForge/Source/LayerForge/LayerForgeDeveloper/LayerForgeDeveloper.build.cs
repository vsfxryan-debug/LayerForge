using UnrealBuildTool;
using System.IO;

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
		
		// Add include paths recursively
		string PublicDir = Path.Combine(ModuleDirectory, "Public");
		PublicIncludePaths.Add(PublicDir);
		foreach (string dir in Directory.GetDirectories(PublicDir, "*", SearchOption.AllDirectories))
		{
			PublicIncludePaths.Add(dir);
		}
		
		string PrivateDir = Path.Combine(ModuleDirectory, "Private");
		PrivateIncludePaths.Add(PrivateDir);
		foreach (string dir in Directory.GetDirectories(PrivateDir, "*", SearchOption.AllDirectories))
		{
			PrivateIncludePaths.Add(dir);
		}
	}
}
using UnrealBuildTool;

public class SelectorUncookedOnly : ModuleRules
{
	public SelectorUncookedOnly(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		// Runtime module internals (data asset, Blueprint library) used by the Select K2 node.
		PrivateIncludePaths.Add(System.IO.Path.Combine(GetModuleDirectory("Selector"), "Private"));

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"BlueprintGraph",
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"KismetCompiler",
				"UnrealEd",
				"Slate",
				"SlateCore",
				"StructUtilsEditor",
				"Selector",
			}
		);
	}
}

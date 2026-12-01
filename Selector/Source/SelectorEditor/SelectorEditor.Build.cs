// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class SelectorEditor: ModuleRules
{
	public SelectorEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicIncludePaths.AddRange(
			new string[] {
				// ... add public include paths required here ...
			}
			);
				
		
		PrivateIncludePaths.AddRange(
			new string[] {
				// ... add other private include paths required here ...
				// Runtime module internals (data asset, entry tree, runtime state) used by the asset editor.
				System.IO.Path.Combine(GetModuleDirectory("Selector"), "Private"),
			}
			);
			
		
		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				// ... add other public dependencies that you statically link with here ...
			}
			);
			
		
		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				// EKeys (right-click detection in the graph node widget).
				"InputCore",
				"AssetTools",
				"UnrealEd",
				"PropertyEditor",
				"Projects",
				"ToolMenus",
				"GraphEditor",
				// AIGraph provides the Behavior Tree style graph base classes (UAIGraph, SGraphNodeAI, ...).
				"AIGraph",
				"KismetWidgets",
				"BlueprintGraph",
				"ClassViewer",
				"ContentBrowser",
				"Kismet",

				"Selector", "KismetWidgets"
				// ... add private dependencies that you statically link with here ...	
			}
			);
		
		
		DynamicallyLoadedModuleNames.AddRange(
			new string[]
			{
				// ... add any modules that your module loads dynamically here ...
			}
			);
	}
}

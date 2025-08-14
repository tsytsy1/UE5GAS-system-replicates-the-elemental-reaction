// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class MHY : ModuleRules
{
	public MHY(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core",
			"CoreUObject",
			"Engine", "InputCore", 
			"EnhancedInput" ,
			"GameplayTags",
			"EnhancedInput",
			"GameplayTasks"
		});
	}
}

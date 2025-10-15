// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Quest8 : ModuleRules
{
	public Quest8(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput" ,
            "NavigationSystem" ,
            "AIModule"
        });
    }
}

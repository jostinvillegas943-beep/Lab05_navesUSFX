// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Naves_USFX052026 : ModuleRules
{
	public Naves_USFX052026(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
	}
}

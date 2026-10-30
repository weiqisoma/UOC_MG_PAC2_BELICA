// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class PAC1_Unreal_FINAL : ModuleRules
{
	public PAC1_Unreal_FINAL(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"PAC1_Unreal_FINAL",
			"PAC1_Unreal_FINAL/Variant_Platforming",
			"PAC1_Unreal_FINAL/Variant_Platforming/Animation",
			"PAC1_Unreal_FINAL/Variant_Combat",
			"PAC1_Unreal_FINAL/Variant_Combat/AI",
			"PAC1_Unreal_FINAL/Variant_Combat/Animation",
			"PAC1_Unreal_FINAL/Variant_Combat/Gameplay",
			"PAC1_Unreal_FINAL/Variant_Combat/Interfaces",
			"PAC1_Unreal_FINAL/Variant_Combat/UI",
			"PAC1_Unreal_FINAL/Variant_SideScrolling",
			"PAC1_Unreal_FINAL/Variant_SideScrolling/AI",
			"PAC1_Unreal_FINAL/Variant_SideScrolling/Gameplay",
			"PAC1_Unreal_FINAL/Variant_SideScrolling/Interfaces",
			"PAC1_Unreal_FINAL/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

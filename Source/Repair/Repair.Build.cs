// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Repair : ModuleRules
{
	public Repair(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"CableComponent"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { "Json" });

		// StageGeneratorのデブリメッシュ列挙用(エディタ専用)
		if (Target.bBuildEditor)
		{
			PrivateDependencyModuleNames.Add("AssetRegistry");
		}

		PublicIncludePaths.AddRange(new string[] {
			"Repair",
			"Repair/Variant_Platforming",
			"Repair/Variant_Platforming/Animation",
			"Repair/Variant_Combat",
			"Repair/Variant_Combat/AI",
			"Repair/Variant_Combat/Animation",
			"Repair/Variant_Combat/Gameplay",
			"Repair/Variant_Combat/Interfaces",
			"Repair/Variant_Combat/UI",
			"Repair/Variant_SideScrolling",
			"Repair/Variant_SideScrolling/AI",
			"Repair/Variant_SideScrolling/Gameplay",
			"Repair/Variant_SideScrolling/Interfaces",
			"Repair/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}

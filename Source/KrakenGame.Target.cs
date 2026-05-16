// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class KrakenGameTarget : TargetRules
{
	public KrakenGameTarget(TargetInfo target) : base(target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("KrakenGame");
	}
}

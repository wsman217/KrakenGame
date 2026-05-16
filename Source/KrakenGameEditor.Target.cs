// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class KrakenGameEditorTarget : TargetRules
{
	public KrakenGameEditorTarget( TargetInfo target) : base(target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("KrakenGame");
	}
}

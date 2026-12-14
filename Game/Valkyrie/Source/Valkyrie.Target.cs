using UnrealBuildTool;
using System.Collections.Generic;

public class ValkyrieTarget : TargetRules
{
	public ValkyrieTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		ExtraModuleNames.Add("Valkyrie");
	}
}

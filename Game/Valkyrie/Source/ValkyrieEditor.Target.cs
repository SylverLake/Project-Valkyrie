using UnrealBuildTool;
using System.Collections.Generic;

public class ValkyrieEditorTarget : TargetRules
{
	public ValkyrieEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		ExtraModuleNames.Add("Valkyrie");
	}
}

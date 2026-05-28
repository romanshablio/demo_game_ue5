using UnrealBuildTool;
using System.Collections.Generic;

public class CoursePrototypeTarget : TargetRules
{
	public CoursePrototypeTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("CoursePrototype");
	}
}

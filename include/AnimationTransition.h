#pragma once

#include <memory>
#include <variant>
#include <vector>

class Animation;

struct Variable {
	std::string name;
	std::variant<std::monostate, float, int, bool> value;
};

/// <summary>
/// Represents a transition between animations, 
/// triggered by a condition and associated with a target animation.
/// </summary>
struct AnimatioTransition {
	std::string trigger;

	std::shared_ptr<Animation> toAnimation;

	std::vector<Variable> conditions;

	std::string conditionVariableName;

	std::variant<std::monostate, float, int, bool> conditionVariableValue;

	/// <summary>
	/// Constructs an AnimationTransition object, specifying the target animation and optional transition conditions.
	/// </summary>
	/// <param name="toAnimation">A shared pointer to the target Animation to transition to.</param>
	/// <param name="trigger">An optional string specifying the trigger for the transition. Defaults to an empty string.</param>
	/// <param name="conditionVariableName">An optional string specifying the name of the condition variable for the transition. Defaults to an empty string.</param>
	/// <param name="variableValueName">An optional variant value (float, int, bool, or monostate) representing the value to compare against the condition variable. Defaults to 0.</param>
	AnimatioTransition(
		std::shared_ptr<Animation> toAnimation, 
		std::string trigger = "",
		std::string conditionVariableName = "",
		std::variant<std::monostate, float, int, bool> variableValueName = 0):
		toAnimation(toAnimation),
		trigger(trigger),
		conditionVariableName(conditionVariableName),
		conditionVariableValue(variableValueName){
	}
};
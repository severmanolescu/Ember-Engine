#include <Animation.h>

void Animation::addTransition(std::shared_ptr<AnimatioTransition> transition) {
	if (!transition) return;

	transitions.push_back(transition);
}

std::shared_ptr<Animation> Animation::setTrigger(std::string trigger) {
	for (auto transition : transitions) {
		if (transition->trigger.compare(trigger) == 0) {
			return transition->toAnimation;
		}
	}

	return nullptr;
}

std::shared_ptr<Animation> Animation::setVariable(std::string variableName, std::variant<std::monostate, float, int, bool> variableValue) {
	for (auto transition : transitions) {
		if (transition->conditionVariableName.compare(variableName) == 0 && 
			transition->conditionVariableValue == variableValue) {
			return transition->toAnimation;
		}
	}

	return nullptr;
}
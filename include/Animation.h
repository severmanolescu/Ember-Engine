#pragma once

#include <vector>

#include <string>

#include <AnimationTransition.h>

class Animation {
public:
	float startU;
	float startV;

	float height;
	float width;

	bool loop;

	int maxFrame;
	float frameTime;

	std::string path;

	std::vector<std::shared_ptr<AnimatioTransition>> transitions;

	/// <summary>
	/// Initializes an Animation object with specified frame and texture parameters.
	/// </summary>
	/// <param name="maxFrame">The maximum number of frames in the animation.</param>
	/// <param name="frameTime">The duration of each frame in seconds.</param>
	/// <param name="loop">Whether the animation should loop when it reaches the end.</param>
	/// <param name="startU">The starting U coordinate for the texture.</param>
	/// <param name="startV">The starting V coordinate for the texture.</param>
	/// <param name="height">The height of each animation frame.</param>
	/// <param name="width">The width of each animation frame.</param>
	/// <param name="path">The file path to the animation texture.</param>
	Animation(
		int maxFrame,
		float frameTime,
		bool loop,
		float startU,
		float startV,
		float height,
		float width,
		std::string path) :
		maxFrame(maxFrame),
		frameTime(frameTime),
		loop(loop),
		startU(startU),
		startV(startV),
		height(height),
		width(width),
		path(path)
	{}

	void addTransition(std::shared_ptr<AnimatioTransition> transition);

	std::shared_ptr<Animation> setTrigger(std::string trigger);

	std::shared_ptr<Animation> setVariable(std::string variableName, std::variant<std::monostate, float, int, bool> variableValue);
};

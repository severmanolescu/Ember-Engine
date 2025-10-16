#pragma once

#include "SpriteRenderer.h"
#include "Animation.h"

#include <memory>

#include <GLFW/glfw3.h>

class Animator {
public:
	int curFrame;

	float timer;

	bool isPlaying;

	float frameWidth;

	std::vector<Variable> variables;

	std::shared_ptr<Animation> animation;
	std::shared_ptr<SpriteRender> renderer;

	/// <summary>
	/// Initializes an Animator object with the given animation and sprite renderer, setting up the initial frame and texture.
	/// </summary>
	/// <param name="animation">A shared pointer to the Animation object to be used. Defaults to nullptr.</param>
	/// <param name="renderer">A shared pointer to the SpriteRender object responsible for rendering. Defaults to nullptr.</param>
	Animator(std::shared_ptr<Animation> animation = nullptr, std::shared_ptr<SpriteRender> renderer = nullptr);

	/// <summary>
	/// Sets the current animation and updates the renderer with the animation's texture and frame information.
	/// </summary>
	/// <param name="animation">A shared pointer to the Animation object to be set.</param>
	void setAnimation(std::shared_ptr<Animation> animation);

	/// <summary>
	/// Updates the animation state based on the elapsed time and advances the current frame if necessary.
	/// </summary>
	/// <param name="deltaTime">The time in seconds since the last update.</param>
	void update(float deltaTime);

	/// <summary>
	/// Sets a trigger for the current animation and updates the animation if a new one is returned.
	/// </summary>
	/// <param name="trigger">The name of the trigger to set for the animation.</param>
	void setTriger(std::string trigger);

	/// <summary>
	/// Sets the value of a variable in the animation and updates the animation if necessary.
	/// </summary>
	/// <param name="variableName">The name of the variable to set.</param>
	/// <param name="variableValue">The value to assign to the variable. Can be empty (monostate), float, int, or bool.</param>
	void setVariable(std::string variableName, std::variant<std::monostate, float, int, bool> variableValue);

	void addVariable(Variable variable) {
		variables.push_back(variable);
	}

	/// <summary>
	/// Sets the playback state to playing.
	/// </summary>
	void play() {
		isPlaying = true;
	}
	
	/// <summary>
	/// Pauses playback by setting the isPlaying flag to false.
	/// </summary>
	void pause() {
		isPlaying = false;
	}

	/// <summary>
	/// Resets the animation state to its initial values.
	/// </summary>
	void reset() {
		curFrame = 0;
		timer = 0;
		isPlaying = true;
	}
};
#pragma once

#include <string>

#include "Animator.h"
#include "Transform.h"
#include "SpriteRenderer.h"

class GameObject {
public:
	std::string name;

	std::shared_ptr<Animator> animator;

	Transform transform;
	std::shared_ptr<SpriteRender> renderer;

	/// <summary>
	/// Constructs a new GameObject with a default name and an associated Transform.
	/// </summary>
	GameObject() {
		name = "GameObject";

		renderer = std::make_shared<SpriteRender>();

		animator = nullptr;
	}

	/// <summary>
	/// Constructor to create a GameObject with a a given name
	/// </summary>
	/// <param name="name">The name of the new Gameobject</param>
	GameObject(std::string name): name(name) {
		renderer = std::make_shared<SpriteRender>();

		animator = nullptr;
	}

	/// <summary>
	/// Renders an object using the specified projection matrix and updates its animation state based on the elapsed time.
	/// </summary>
	/// <param name="projection">The projection matrix used for rendering.</param>
	/// <param name="deltaTime">The time elapsed since the last frame, used to update the animation.</param>
	void draw(glm::mat4 projection, glm::mat4 view, float deltaTime) {
		glm::mat4 translation = transform.getTranslation();

		renderer->draw(translation, projection, view);
		
		updateAnimator(deltaTime);
	}
private:
	void updateAnimator(float deltaTime) {
		if (!animator) return;

		animator->update(deltaTime);
	}
};
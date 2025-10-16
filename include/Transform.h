#pragma once

#include <glm.hpp>
#include <gtc/matrix_transform.hpp>

class Transform {
public:
	glm::vec3 position;
	glm::vec3 rotation;
	glm::vec3 scale;

	/// <summary>
	/// Initializes a Transform object with default position, rotation, and scale values.
	/// </summary>
	Transform() {
		position	= glm::vec3(0.0f, 0.0f, 0.0f);
		rotation	= glm::vec3(0.0f, 0.0f, 0.0f);
		scale		= glm::vec3(1.0f, 1.0f, 1.0f);
	}

	/// <summary>
	/// Constructs a transformation matrix representing translation, rotation, and scaling.
	/// </summary>
	/// <returns>A glm::mat4 matrix that applies translation, rotation (around the Z axis), and scaling based on the object's position, rotation, and scale.</returns>
	glm::mat4 getTranslation() {
		glm::mat4 translation = glm::mat4(1.0f);

		translation = glm::translate(translation, position);
		translation = glm::rotate(translation, rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
		translation = glm::scale(translation, scale);

		return translation;
	}
};

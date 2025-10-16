#pragma once

#include "glm.hpp"
#include "gtc/matrix_transform.hpp"

#include <iostream>

class Camera {
public:
	glm::vec3 position;
	float zoom;

	static Camera* instance;

	/// <summary>
	/// Initializes a Camera object with default zoom and position values.
	/// </summary>
	Camera() : zoom(0.5f), position(0.0f, 0.0f, 0.0f) {
		instance = this;
	}

	/// <summary>
	/// Returns a view matrix translated by the current position.
	/// </summary>
	/// <returns>A glm::mat4 representing the view matrix after translation by the position vector.</returns>
	glm::mat4 getViewMatrix() {
		glm::mat4 view = glm::mat4(1.0f);

		view = glm::translate(view, position);

		return view;
	}
	
	/// <summary>
	/// Generates an orthographic projection matrix based on the given aspect ratio and zoom level.
	/// </summary>
	/// <param name="aspectRation">The aspect ratio (width divided by height) of the viewport.</param>
	/// <returns>An orthographic projection matrix (glm::mat4) configured for the specified aspect ratio and zoom.</returns>
	glm::mat4 getProjectionMatrix(float aspectRation) {
		float zoomWidth = aspectRation / zoom;
		float zoomHeight = 1.0f / zoom;

		return glm::ortho(
			-zoomWidth, zoomWidth,
			-zoomHeight, zoomHeight,
			-1.0f, 1.0f
		);
	}

	/// <summary>
	/// Updates the current position to follow the target position by setting the x and y coordinates to the negated values of the target position.
	/// </summary>
	/// <param name="targetPostion">The target position as a glm::vec3 object.</param>
	void followTarget(glm::vec3 targetPostion) {
		position.x = -targetPostion.x;
		position.y = -targetPostion.y;
	}

	/// <summary>
	/// Adjusts the zoom level of the application in response to mouse scroll input.
	/// </summary>
	/// <param name="window">Pointer to the GLFW window receiving the scroll event.</param>
	/// <param name="xoffset">Horizontal scroll offset (unused in this function).</param>
	/// <param name="yoffset">Vertical scroll offset, used to modify the zoom level.</param>
	static void zoomInOut(GLFWwindow* window, double xoffset, double yoffset) {
		if (instance) {
			instance->zoom += yoffset * 0.05f;

			instance->zoom = glm::clamp(instance->zoom, 0.1f, 0.5f);
		}
	}
};

Camera* Camera::instance = nullptr;

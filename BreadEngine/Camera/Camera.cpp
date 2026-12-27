#include "Camera/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

glm::vec3 Camera::GetForward() const 
{
	float y = glm::radians(yaw);
	float p = glm::radians(pitch);

	return glm::normalize(glm::vec3(
		glm::cos(y) * glm::cos(p),
		glm::sin(p),
		glm::sin(y) * glm::cos(p)));
}

glm::vec3 Camera::GetRight() const
{
	return glm::normalize(glm::cross(GetForward(), glm::vec3(0.0f, 1.0f, 0.0f)));
}

glm::mat4 Camera::GetViewMatrix() const
{
	return glm::lookAt(position, position + GetForward(), glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::GetProjectionMatrix() const
{
	return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
}
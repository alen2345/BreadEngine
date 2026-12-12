#pragma once

#include <glm/glm.hpp>

class Camera
{
public:
	glm::vec3 position{ 0.0f, 0.0f, 3.0f };
	float yaw = -90.0f; //degrees. angle limit. right and left
	float pitch = 0.0f; //degrees. angle limit. up and down
	float fov = 60.0f; //vertical field of view
	float aspect = 16.0f / 9.0f;
	float nearPlane = 0.1f;
	float farPlane = 1000.0f;

	glm::vec3 GetForward() const; //direction camera faces
	glm::vec3 GetRight() const;
	glm::mat4 GetViewMatrix() const;
	glm::mat4 GetProjectionMatrix() const;
};
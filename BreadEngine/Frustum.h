#pragma once

#include <glm/glm.hpp>
#include <array>

class Frustum
{
public:
	void ExtractFromMatrix(const glm::mat4& viewProj);
	bool SphereInFrustum(const glm::vec3& center, float radius) const;

private:
	std::array<glm::vec4, 6> m_Planes{}; //XYZ= normal plane, W= distance from origin (x, y, z, w)
};
#include "Camera/Frustum.h"

static glm::vec4 Row(const glm::mat4& m, int r)
{
	return glm::vec4(m[0][r], m[1][r], m[2][r], m[3][r]);
}

static glm::vec4 NormalizePlane(glm::vec4 p)
{
	float len = glm::length(glm::vec3(p));
	return (len > 0.0f) ? (p / len) : p;
}

void Frustum::ExtractFromMatrix(const glm::mat4& vp)
{
	glm::vec4 r0 = Row(vp, 0);
	glm::vec4 r1 = Row(vp, 1);
	glm::vec4 r2 = Row(vp, 2);
	glm::vec4 r3 = Row(vp, 3);

	m_Planes[0] = NormalizePlane(r3 + r0); //left
	m_Planes[1] = NormalizePlane(r3 - r0); //right
	m_Planes[2] = NormalizePlane(r3 + r1); //bottom
	m_Planes[3] = NormalizePlane(r3 - r1); //top
	m_Planes[4] = NormalizePlane(r3 + r2); //near
	m_Planes[5] = NormalizePlane(r3 - r2); //far
}

bool Frustum::SphereInFrustum(const glm::vec3& center, float radius) const
{
	for (const auto& plane : m_Planes)
	{
		float distance = plane.x * center.x + plane.y * center.y + plane.z * center.z + plane.w;
		if (distance < -radius)
		{
			return false;
		}
	}
	return true;
}
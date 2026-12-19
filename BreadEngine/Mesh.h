#pragma once

#include <vector>
#include <glm/glm.hpp>

class Mesh
{
public:
	Mesh() = default;
	~Mesh();

	Mesh(const Mesh&) = delete;
	Mesh& operator = (const Mesh&) = delete;

	Mesh(Mesh&& other) noexcept;
	Mesh& operator=(Mesh&& other) noexcept;

	bool Create(const std::vector<float>& vertices,
				const std::vector<unsigned int>& indices);

	void SetupInstancing(int maxInstances); // call once after Create
	void UpdateInstances(const std::vector<glm::mat4>& models); //upload matrices 
	void DrawInstanced(int count) const; // draw N instances in 1 call
	void Draw() const;
	void Destroy(); // Safe call than once

private:
	unsigned int m_VAO = 0;
	unsigned int m_VBO = 0;
	unsigned int m_EBO = 0;
	unsigned int m_InstanceVBO = 0;
	int	m_IndexCount = 0;
	int m_MaxInstances = 0;
};
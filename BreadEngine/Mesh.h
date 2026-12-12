#pragma once

#include <vector>

class Mesh
{
public:
	Mesh() = default;
	~Mesh();

	Mesh(const Mesh&) = delete;
	Mesh& operator = (const Mesh&) = delete;

	bool Create(const std::vector<float>& vertices,
				const std::vector<unsigned int>& indices);

	void Draw() const;
	void Destroy(); // Safe call than once

private:
	unsigned int m_VAO = 0;
	unsigned int m_VBO = 0;
	unsigned int m_EBO = 0;
	int	m_IndexCount = 0;
};
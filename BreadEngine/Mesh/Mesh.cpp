#include "Mesh/Mesh.h"
#include "Debug/Profiler.h"

#include <glad/glad.h>

bool Mesh::Create(const std::vector<float>& vertices,
				const std::vector<unsigned int>& indices)
{
	Destroy();

	const int stride = 8 * sizeof(float);

	if (vertices.empty() || indices.empty())
	{
		return false;
	}

	m_IndexCount = (int)indices.size();

	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(1, &m_VBO);
	glGenBuffers(1, &m_EBO); 

	glBindVertexArray(m_VAO);

	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW); // SIZE in BYTES

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW); // VAO

	//Attribute 0 : Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
	glEnableVertexAttribArray(0);

	//Attribute 1 : Normal
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	//Attribute 2 : UVs
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindVertexArray(0); //
	return true;
}

void Mesh::SetupInstancing(int maxInstances)
{
	m_MaxInstances = maxInstances;

	glBindVertexArray(m_VAO);

	glGenBuffers(1, &m_InstanceVBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_InstanceVBO);

	glBufferData(GL_ARRAY_BUFFER, maxInstances * sizeof(glm::mat4), nullptr, GL_DYNAMIC_DRAW);

	std::size_t vec4Size = sizeof(glm::vec4);
	for(int i = 0; i < 4; ++i)
	{
		glEnableVertexAttribArray(3 + i);
		glVertexAttribPointer(3 + i, 4, GL_FLOAT, GL_FALSE, sizeof(glm::mat4), (void*)(i * vec4Size));
		glVertexAttribDivisor(3 + i, 1); // advance once per instance
	}

	glBindVertexArray(0);
}

void Mesh::UpdateInstances(const std::vector<glm::mat4>& models)
{
	glBindBuffer(GL_ARRAY_BUFFER, m_InstanceVBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, (GLsizeiptr)(models.size() * sizeof(glm::mat4)), models.data());
}

void Mesh::DrawInstanced(int count) const
{
	glBindVertexArray(m_VAO);
	glDrawElementsInstanced(GL_TRIANGLES, m_IndexCount, GL_UNSIGNED_INT, (void*)0, count);
	glBindVertexArray(0);

	Profiler::Get().AddDrawCall(m_IndexCount / 3 * count); // report triangle total
}

void Mesh::Draw() const
{
	glBindVertexArray(m_VAO);
	glDrawElements(GL_TRIANGLES, m_IndexCount, GL_UNSIGNED_INT, (void*)0);
	glBindVertexArray(0);

	Profiler::Get().AddDrawCall(m_IndexCount / 3);
}

void Mesh::Destroy()
{
	if (m_EBO)
	{
		glDeleteBuffers(1, &m_EBO);
		m_EBO = 0;
	}

	if (m_VBO)
	{
		glDeleteBuffers(1, &m_VBO);
		m_VBO = 0;
	}

	if (m_VAO)
	{
		glDeleteVertexArrays(1, &m_VAO);
		m_VAO = 0;
	}

	if (m_InstanceVBO)
	{
		glDeleteBuffers(1, &m_InstanceVBO);
		m_InstanceVBO = 0;
	}

	m_IndexCount = 0;
}

Mesh::Mesh(Mesh&& other) noexcept 
	: m_VAO(other.m_VAO), m_VBO(other.m_VBO), m_EBO(other.m_EBO),
	m_InstanceVBO(other.m_InstanceVBO), m_IndexCount(other.m_IndexCount),
	m_MaxInstances(other.m_MaxInstances)
{
	other.m_VAO = other.m_VBO = other.m_EBO = other.m_InstanceVBO = 0;
	other.m_IndexCount = other.m_MaxInstances = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept
{
	if (this != &other)
	{
		Destroy();

		m_VAO = other.m_VAO;
		m_VBO = other.m_VBO;
		m_EBO = other.m_EBO;
		m_InstanceVBO = other.m_InstanceVBO;
		m_IndexCount = other.m_IndexCount;
		m_MaxInstances = other.m_MaxInstances;

		other.m_VAO = other.m_VBO = other.m_EBO = other.m_InstanceVBO = 0;
		other.m_IndexCount = other.m_MaxInstances = 0;
	}

	return *this;
}

Mesh::~Mesh()
{
	Destroy();
}
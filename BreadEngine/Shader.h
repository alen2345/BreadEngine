#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class Shader
{
public:
	Shader() = default;
	~Shader();

	Shader(const Shader&) = delete;
	Shader& operator=(const Shader&) = delete;

	bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);
	void Destroy(); //Safe Switch

	void Bind() const; //Activate shader
	static void Unbind();

	void SetInt(const char* name, int value) const;
	void SetFloat(const char* name, float value) const;
	void SetVec3(const char* name, const glm::vec3& value) const;
	void SetMat4(const char* name, const glm::mat4& value) const;
	void SetMat3(const char* name, const glm::mat3& value) const;

private:
	static bool ReadFile(const std::string& path, std::string& out);
	static GLuint Compile(GLenum type, const std::string& source, const std::string& name);

	GLuint m_Program = 0;
};
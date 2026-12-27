#include "Shader/Shader.h"

#include <glm/gtc/type_ptr.hpp>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <vector>

bool Shader::ReadFile(const std::string& path, std::string& out)
{
	std::ifstream file(path);
	if (!file.is_open())
	{
		std::printf("Shader: could not open file '%s'\n", path.c_str());
		return false;
	}

	std::stringstream ss;
	ss << file.rdbuf();
	out = ss.str();
	return true;
}

GLuint Shader::Compile(GLenum type, const std::string& source, const std::string& name)
{
	GLuint shader = glCreateShader(type);
	const char* src = source.c_str();
	glShaderSource(shader, 1, &src, nullptr); //give gl the input
	glCompileShader(shader); //gl compile

	GLint ok = 0;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
	if (!ok)
	{
		GLint len = 0;
		glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
		std::vector<char> log(len > 1 ? len : 1);
		glGetShaderInfoLog(shader, (GLsizei)log.size(), nullptr, log.data());
		std::printf("Shader compile error in '%s'\n%s\n", name.c_str(), log.data());
		glDeleteShader(shader);
		return 0;
	}

	return shader;
}

bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath)
{
	Destroy(); //reloading program = delete old program

	std::string vsSource, fsSource;
	if  (!ReadFile(vertexPath, vsSource) || !ReadFile(fragmentPath, fsSource))
	{
		return false;
	}

	GLuint vs = Compile(GL_VERTEX_SHADER, vsSource, vertexPath);
	GLuint fs = Compile(GL_FRAGMENT_SHADER, fsSource, fragmentPath);

	if (!vs || !fs)
	{
		glDeleteShader(vs); // Delete Shader
		glDeleteShader(fs);
		return false;
	}

	//Link vertex and fragment to program
	GLuint program = glCreateProgram();
	glAttachShader(program, vs);
	glAttachShader(program, fs);
	glLinkProgram(program);

	glDetachShader(program, vs);
	glDetachShader(program, fs);
	glDeleteShader(vs);
	glDeleteShader(fs);

	GLint ok = 0;
	glGetProgramiv(program, GL_LINK_STATUS, &ok);
	if (!ok)
	{
		GLint len = 0;
		glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
		std::vector<char> log(len > 1 ? len : 1);
		glGetProgramInfoLog(program, (GLsizei)log.size(), nullptr, log.data());
		std::printf("Shader link error:\n%s\n", log.data());
		glDeleteProgram(program);
		return false;
	}

	m_Program = program;
	return true;
}

void Shader::Destroy() 
{
	if (m_Program)
	{
		glDeleteProgram(m_Program);
		m_Program = 0;
	}
}

Shader::~Shader() { Destroy(); }

void Shader::Bind() const { glUseProgram(m_Program); }
void Shader::Unbind() { glUseProgram(0); }

static GLint Loc(GLuint program, const char* name)
{
	GLint loc = glGetUniformLocation(program, name);
	if (loc == -1)
	{
		std::printf("WARNING: uniform '%s' not found (or unused) in shader\n", name);
	}
	return loc;
}

void Shader::SetInt(const char* name, int v) const
{
	glUniform1i(Loc(m_Program, name), v);
}

void Shader::SetFloat(const char* name, float v) const
{
	glUniform1f(Loc(m_Program, name), v);
}

void Shader::SetVec3(const char* name, const glm::vec3& v) const
{
	glUniform3fv(Loc(m_Program, name), 1, glm::value_ptr(v));
}

void Shader::SetMat4(const char* name, const glm::mat4& m) const
{
	glUniformMatrix4fv(Loc(m_Program, name), 1, GL_FALSE, glm::value_ptr(m));
}

void Shader::SetMat3(const char* name, const glm::mat3& m) const
{
	glUniformMatrix3fv(Loc(m_Program, name), 1, GL_FALSE, glm::value_ptr(m));
}
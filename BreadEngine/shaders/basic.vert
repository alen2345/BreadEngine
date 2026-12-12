#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 uModel; // object -> world
uniform mat4 uView; // world -> camera
uniform mat4 uProjection; //camera -> screen (perspective)

void main()
{
	gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0f);
}


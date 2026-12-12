#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 uModel; // object -> world
uniform mat4 uView; // world -> camera
uniform mat4 uProjection; //camera -> screen (perspective)

out vec3 vPos; //sent on to the fragment shader

void main()
{
	vPos = aPos;
	gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0f);
}


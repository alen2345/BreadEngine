#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aUV;
layout (location = 3) in mat4 aInstanceModel;

uniform mat4 uView; // world -> camera
uniform mat4 uProjection; //camera -> screen (perspective)

out vec3 vWorldPos;
out vec3 vNormal;
out vec2 vUV; //sent on to the fragment shader

void main()
{
	vec4 worldPos = aInstanceModel * vec4(aPos, 1.0);
	vWorldPos = worldPos.xyz;

	mat3 normalMatrix = transpose(inverse(mat3(aInstanceModel)));
	vNormal = normalize(normalMatrix * aNormal);


	vUV = aUV;
	gl_Position = uProjection * uView * worldPos;
}


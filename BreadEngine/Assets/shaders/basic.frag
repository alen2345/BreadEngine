#version 330 core
in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform sampler2D uTexture;
uniform vec3 uLightDir;
uniform vec3 uLightColor;
uniform vec3 uViewPos;
uniform float uAmbientStrength;
uniform float uSpecularStrength;
uniform float uShininess;

void main()
{
	vec3 normal = normalize(vNormal);
	vec3 lightDir = normalize(-uLightDir);

	vec3 ambient = uAmbientStrength * uLightColor;

	float diff = max(dot(normal, lightDir), 0.0);
	vec3 diffuse = diff * uLightColor;

	vec3 viewDir = normalize(uViewPos - vWorldPos);
	vec3 halfwayDir = normalize(lightDir + viewDir);
	float spec = pow(max(dot(normal, halfwayDir), 0.0), uShininess);
	vec3 specular = uSpecularStrength * spec * uLightColor;

	vec4 texColor = texture(uTexture, vUV);
	vec3 lighting = (ambient + diffuse + specular) * texColor.rgb;

	FragColor = vec4(lighting, texColor.a);
}
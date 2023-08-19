#version 450

layout(binding = 1) uniform UniformBufferMaterial
{
    vec4 diffuseAlbedo;
    vec3 fresnelR0;
	float roughness;
} material;

layout(binding = 2) uniform sampler2D sampDiffuse;
layout(binding = 3) uniform sampler2D sampNormal;

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec2 fragTexCoord;


layout(location = 0) out vec4 outColor;

void main() 
{
	vec4 col = vec4(fragColor * texture(sampDiffuse, fragTexCoord).rgb, 1.0);
    outColor = col * material.diffuseAlbedo;
}

#version 330 core

layout (location = 0) in vec3 Pos; 
layout (location = 1) in vec3 Normal; // for A2 we grab the normal attribute we've already set up on cpu side

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix; //transforms normals to world space

// AI explaination: "out" variables are interpolated across the triangle by the rasterizer
// passed to the fragment shader as "in" variables with the same name.
out vec3 vWorldPos; //varying
out vec3 vWorldNormal;

void main()
{
    vec4 worldPos = model * vec4(Pos, 1.0); // w = 1 because it's a point (translation applies)
    vWorldPos    = worldPos.xyz;
    vWorldNormal = normalMatrix * Normal;   // not normalized here, the fragment shader does it
    gl_Position  = projection * view * worldPos;
}
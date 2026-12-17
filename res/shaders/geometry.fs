#version 330 core
#define MAX_LIGHTS 4 

in vec3 vWorldPos;
in vec3 vWorldNormal;

out vec4 FragColor;

struct Light { vec3 position; vec3 color; };
uniform Light lights[MAX_LIGHTS]; //UBO to allow more than one light (instead of several individuao uniforms)
uniform int   lightCount;
uniform vec3  eyePos;
uniform vec3  fUnlit;    // 0.5 * c_cool, computed on the CPU
uniform vec3  warmColor; // c_warm, computed on the CPU

vec3 lit(vec3 l, vec3 n, vec3 v)   // f_lit, Eq. 5.21 rtr4
{
    vec3 r_l = reflect(-l, n);      // 2(n.l)n - l
    float s = clamp(100.0 * dot(r_l, v) - 97.0, 0.0, 1.0);
    vec3 highlightColor = vec3(2.0, 2.0, 2.0);
    return mix(warmColor, highlightColor, s);
}

void main()
{
    vec3 n = normalize(vWorldNormal);
    vec3 v = normalize(eyePos - vWorldPos);
    vec3 color = fUnlit;    // unlit term
    for (int i = 0; i < lightCount; ++i)
    {
        vec3 l = normalize(lights[i].position - vWorldPos);
        float NdL = clamp(dot(n, l), 0.0, 1.0);             // (l.n)+
        color += NdL * lights[i].color * lit(l, n, v);      // light-intensity factor * f_lit
    }
    FragColor = vec4(color, 1.0);
}
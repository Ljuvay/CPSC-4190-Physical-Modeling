#version 330 core

out vec4 FragColor;

in vec3 vPos;

float random (vec2 st) {
    return fract(sin(dot(st,
                         vec2(12.9898,78.233)))*
        43758.5453123);
}

void main()
{
    float color = random(vec2(1.0));
    FragColor = vec4(1.0 ,0.0 ,1.0, 1.0);
}


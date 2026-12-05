#version 330 core

uniform mat4 view;
uniform mat4 projection;
uniform mat4 model;

layout(location = 0) in vec3 aPos;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);

    float dist = length((view * model * vec4(aPos, 1.0)).xyz);
    gl_PointSize = 20.0 / dist;  // example: shrink with distance!
}

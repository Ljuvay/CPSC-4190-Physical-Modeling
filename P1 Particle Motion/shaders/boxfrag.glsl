#version 330 core

out vec4 FragColor;

in vec3 vPos;

void main()
{
    float xCol = (0.5/abs(vPos.x));
    float yCol = (0.5/abs(vPos.y));
    float zCol = (0.5/abs(vPos.z));

    FragColor = vec4(xCol, yCol, zCol, 1.0f);
}

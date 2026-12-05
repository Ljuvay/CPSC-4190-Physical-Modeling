#version 330 core

out vec4 FragColor;

in vec3 vColor;
in vec2 vUV;
in float vRadius;

void main()
{
    float dist = length(vUV);
    if(dist > vRadius) discard;
    if(dist > vRadius - 0.1){
        FragColor = vec4(0.0,0.0,0.0,1.0);
    }else{
        FragColor = vec4(0.4,0.4,1.0, 1.0);
    }
}

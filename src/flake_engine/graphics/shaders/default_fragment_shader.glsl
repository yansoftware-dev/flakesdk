#version 330 core

in vec3 vColor; 
in vec2 vTexCoord;

out vec4 FragColor;

uniform sampler2D tex;

void main() {
    if (texture(tex, vTexCoord).a < 0.1)
        discard;
    else {
        FragColor = texture(tex, vTexCoord);
    }
}
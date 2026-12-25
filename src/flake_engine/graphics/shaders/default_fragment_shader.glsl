#version 330 core

in vec3 vColor; 
in vec2 vTexCoord;
flat in int vTextureID;

out vec4 FragColor;
uniform sampler2D textures;

void main() {
    if (texture(textures, vTexCoord).a < 0.1)
        discard;
    else {
        FragColor = texture(textures, vec3(vTexCoord.xy, vTextureID));
    }
}
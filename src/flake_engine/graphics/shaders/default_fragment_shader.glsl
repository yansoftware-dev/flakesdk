#version 330 core

in vec3 vColor; 
in vec2 vTexCoord;
flat in int vTextureID;

out vec4 FragColor;
uniform sampler2DArray texture_array;

void main() {
    if (vTextureID == 0){
        FragColor = vec4(vColor, 1);
    } else {
        vec4 sampleColor = texture(texture_array, vec3(vTexCoord, float(vTextureID - 1)));
        if (sampleColor.a < 0.1) {
            discard;
        }
        FragColor = sampleColor;
    }
}
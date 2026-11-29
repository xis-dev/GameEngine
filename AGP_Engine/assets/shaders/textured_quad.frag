#version 430 core

// Output
layout (location = 0) out vec4 oFragColour;

// Uniforms
layout (location = 1) uniform sampler2D uTexture;

// Varyings
layout (location = 0) in vec3 vFragPos;
layout (location = 1) in vec2 vUV;

void main() {

    //TODO: Swap with acctual textures.
    oFragColour = vec4(texture(uTexture, vUV).rgb, 1.0);


    //Did you mean vFragColour?
    //oFragColour = vec4(vFragPos, 1.0);
}
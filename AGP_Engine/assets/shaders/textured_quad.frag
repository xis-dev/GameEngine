#version 430 core


// Output(o)
layout (location = 0) out vec4 oFragColour;

// Uniforms(u)
layout (location = 1) uniform sampler2D uSprite; // At

// Varyings(v) from vert shader
layout (location = 0) in vec3 vFragPos;
layout (location = 1) in vec2 vUV;

struct SpriteInfo {
    mat4 mModelMatrix;
    vec2 uvOffset;
    vec2 uvScale;
};

layout (binding = 0, std430) readonly buffer spriteInfos {
    SpriteInfo infos[];
};

void main() {

    //TODO: Swap with acctual textures.
    oFragColour = vec4(texture(uSprite,vUV).rgb, 1.0);


    //Did you mean vFragColour?
    //oFragColour = vec4(vFragPos, 1.0);
}
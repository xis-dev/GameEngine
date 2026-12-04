#version 430 core


// Output(o)
layout (location = 0) out vec4 oFragColour;

// Varyings(v) from vert shader
layout (location = 0) in vec3 vFragPos;
layout (location = 1) in vec2 vUV;
layout (location = 2) flat in int instanceID;

// Uniforms(u)
uniform bool uUseAtlas;
uniform sampler2D uSprite; // At

struct SpriteInfo {
    mat4 mModelMatrix;
    vec2 uvOffset;
    vec2 uvScale;
// alpha channel as blend factor
    vec4 blendColor;
};

uniform SpriteInfo uSingleInstanceInfo;

layout (binding = 0, std430) readonly buffer spriteInfos {
    SpriteInfo infos[];
};


void main() {

    SpriteInfo info = uUseAtlas ? infos[instanceID] : uSingleInstanceInfo;
    vec4 texel = texture(uSprite, vUV);
    // Colour keyed pixels (and unused atlas space) have alpha 0, see ColorKey in Texture2D.h
    if (texel.a <= 0.0) discard;

    vec3 color = mix(texel.rgb, info.blendColor.rgb, info.blendColor.a);
    oFragColour = vec4(color, texel.a);
}
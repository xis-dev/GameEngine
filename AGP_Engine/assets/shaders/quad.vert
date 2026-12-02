#version 430 core

// Vertex attributes(a)
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUV;

// Uniforms(u)
uniform bool uUseAtlas;
uniform mat4 uVPMatrix; // Camera: projection * view, uploaded once per frame

struct SpriteInfo {
    mat4 mModelMatrix;
    vec2 uvOffset;
    vec2 uvScale;
};

uniform SpriteInfo uSingleInstanceInfo;

layout (binding = 0, std430) readonly buffer spriteInfos {
    SpriteInfo infos[];
};

// Vertex varyings(v)
layout (location = 0) out vec3 vPos;
layout (location = 1) out vec2 vUV;

void main() {
    SpriteInfo info;
    if (uUseAtlas) {
       info = infos[gl_InstanceID];
    }
    else {
        info = uSingleInstanceInfo;
    }

    gl_Position = uVPMatrix * info.mModelMatrix * vec4(aPos, 1.0);
    vPos = aPos;
    vUV = aUV;
    vUV += info.uvOffset;
    vUV *= info.uvScale;
}

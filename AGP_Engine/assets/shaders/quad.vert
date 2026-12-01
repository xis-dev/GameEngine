#version 430 core

// Vertex attributes(a)
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aUV;

// Uniforms(u)
layout (location = 0) uniform mat4 uVPMatrix;// Camera: projection * view, uploaded once per frame
layout (location = 2) uniform bool uUseAtlas;

struct SpriteInfo {
    mat4 mModelMatrix;
    vec2 uvOffset;
    vec2 uvScale;
};

layout (binding = 0, std430) readonly buffer spriteInfos {
    SpriteInfo infos[];
};

// Vertex varyings(v)
layout (location = 0) out vec3 vPos;
layout (location = 1) out vec2 vUV;

void main() {
    gl_Position = infos[gl_InstanceID].mModelMatrix * vec4(aPos, 1.0);
    vPos = aPos;
    vUV = aUV;

    if (uUseAtlas) {
        vUV += infos[gl_InstanceID].uvOffset;
        vUV *= infos[gl_InstanceID].uvScale;
    }
}

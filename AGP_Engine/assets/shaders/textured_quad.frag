#version 430 core


// Output(o)
layout (location = 0) out vec4 oFragColour;

// Uniforms(u)
layout (location = 1) uniform sampler2D uSprite; // At

// Varyings(v) from vert shader
layout (location = 0) in vec3 vFragPos;
layout (location = 1) in vec2 vUV;

void main() {
vec4 color = texture(uSprite, vUV);

    //TODO: Color keying out chosen colors
    if (color.a <= 0.0) discard;


    oFragColour = vec4(texture(uSprite,vUV).rgb, 1.0);


    //Did you mean vFragColour?
    //oFragColour = vec4(vFragPos, 1.0);
}
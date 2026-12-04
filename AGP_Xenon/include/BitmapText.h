#pragma once

#include <memory>
#include <string>
#include <vector>

#include "glm/vec2.hpp"

#include "AGP_Engine/Core/Level.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Resources/Texture2D.h"

// Tiny fixed-capacity text label drawn with Font8x8.bmp (ASCII 32-159).
// One entity per character; set() just swaps each glyph's uv rect, so updating a score every frame is cheap.
// White only: tinting would break the shader's magenta colour key (see Health.cpp).
class BitmapText {
public:
    // `origin` is the left edge / vertical centre of the label, `glyphHalf` the Transform scale of one glyph
    // (1.0 = 16 px per character at the default 512x512 window).
    void init(AGPEngine::Level& level, glm::vec2 origin, int maxChars, float glyphHalf);
    void set(const std::string& text);

private:
    std::vector<AGPEngine::SpriteRenderer*> m_glyphs{};
    std::shared_ptr<const AGPEngine::SpriteSheet> m_sheet{};
    std::string m_last{"\x01"};
};
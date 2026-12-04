//
// Created by Joni on 04/12/2026.
//

#include "include/BitmapText.h"

#include <algorithm>

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"
#include "include/XenonCommon.h"

using namespace AGPEngine;

namespace {
    constexpr int FontCols = 8;
    constexpr int FontRows = 16;
}

void BitmapText::init(Level& level, glm::vec2 origin, int maxChars, float glyphHalf) {
    auto handle = Engine::GetTextureManager()->getHandle(Xenon::Tex::Font);
    m_sheet = SpriteSheet::Create(handle, FontCols, FontRows);

    m_glyphs.clear();
    for (int i = 0; i < maxChars; ++i) {
        auto* ent = level.createEntity();
        ent->transform->setPosition({origin.x + glyphHalf * (1.0f + 2.0f * static_cast<float>(i)), origin.y});
        ent->transform->setScale({glyphHalf, glyphHalf});
        m_glyphs.push_back(ent->addComponent<SpriteRenderer>(handle));
    }
    m_last = "\x01";
    set("");
}

void BitmapText::set(const std::string& text) {
    if (!m_sheet) return;

    std::string padded = text.substr(0, m_glyphs.size());
    padded.resize(m_glyphs.size(), ' ');
    if (padded == m_last) return;
    m_last = padded;

    for (size_t i = 0; i < m_glyphs.size(); ++i) {
        const int code = std::clamp(static_cast<int>(static_cast<unsigned char>(padded[i])) - 32, 0, FontCols * FontRows - 1);
        const int visualRow = code / FontCols;
        const int col = code % FontCols;
        const auto& region = m_sheet->frames[static_cast<size_t>((FontRows - 1 - visualRow) * FontCols + col)];
        m_glyphs[i]->setOffset(region.offset.x, region.offset.y);
        m_glyphs[i]->resize(region.scale.x, region.scale.y);
    }
}

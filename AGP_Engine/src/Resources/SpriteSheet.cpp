#include "Resources/SpriteSheet.h"

#include <iostream>

#include "Core/Engine.h"
#include "AGP_Engine/Resources/Texture2D.h"

namespace AGPEngine {
    std::shared_ptr<const SpriteSheet> SpriteSheet::Create(
        ResourceHandle<Texture2D> tex,
        uint32_t cols,
        uint32_t rows,
        const glm::vec2& frameSize) {
        if (!tex) return nullptr;

        auto* texture = Engine::GetTextureManager()->get(tex);
        if (!texture) return nullptr;

        if (texture->getSamplerInfo().samplerIsRepeat()) {
            std::cerr << "AGP_ENGINE::SPRITESHEET: Cannot generate spritesheet from a texture who's sampler is able to repeat. Consider using ClampToEdge or ClampToBorder.\n";
            return nullptr;
        }

        auto sheet = std::make_shared<SpriteSheet>();
        sheet->texture = tex;
        const auto& image = texture->getTextureData().image;
        sheet->frameSizePx = {static_cast<float>(image.width) / cols,
                              static_cast<float>(image.height) / rows};
        if (frameSize != glm::vec2(-1.0f)) {
            sheet->frameSizePx = frameSize;
        }

        const glm::vec2 scale{1.0f / cols, 1.0f / rows};
        for (uint32_t i = 0; i < cols * rows; ++i) {
            const uint32_t column = i % cols;
            const uint32_t row = i / cols;
            sheet->frames.push_back({glm::vec2(column * scale.x, row * scale.y), scale});
        }
        return sheet;
    }
}

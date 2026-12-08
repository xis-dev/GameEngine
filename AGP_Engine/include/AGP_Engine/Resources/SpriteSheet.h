#pragma once

#include <memory>
#include <vector>

#include "AGP_Engine/Resources/Resource.h"
#include "AGP_Engine/Resources/TextureTypes.h"
#include "glm/vec2.hpp"

namespace AGPEngine {
    class Texture2D;

    struct SpriteSheet {
        ResourceHandle<Texture2D> texture;
        std::vector<Region> frames;
        glm::vec2 frameSizePx;

        static std::shared_ptr<const SpriteSheet> Create(
            ResourceHandle<Texture2D> tex,
            uint32_t cols,
            uint32_t rows,
            const glm::vec2& frameSize = glm::vec2(-1.0f));
    };
}

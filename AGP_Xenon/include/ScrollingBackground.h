#pragma once

#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Resources/Texture2D.h"
#include "glm/vec2.hpp"

namespace AGPEngine {
    class SpriteRenderer;
}

namespace Xenon {

    // Add a SpriteRenderer first and use a texture loaded with repeating samplers on both axes.
    class ScrollingBackground : public AGPEngine::Component {
    public:
        struct Config {
            AGPEngine::ResourceHandle<AGPEngine::Texture2D> texture{};
            glm::vec2 center{0.0f};
            glm::vec2 viewSize{16.0f, 12.0f};
            glm::vec2 speed{0.0f, 1.0f};
            float unitsPerPixel{1.0f};
        };

        ScrollingBackground() = default;
        explicit ScrollingBackground(const Config& config) : m_config(config) {}

        void setConfig(const Config& config) { m_config = config; }
        void onBegin(const AGPEngine::Level& level) override;
        void update(float deltaTime) override;

    private:
        Config m_config{};
        AGPEngine::SpriteRenderer* m_sprite{};
        glm::vec2 m_tileSize{1.0f};
        glm::vec2 m_offset{};
    };
}

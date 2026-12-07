#pragma once

#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Resources/Texture2D.h"
#include "glm/vec2.hpp"
#include "glm/vec4.hpp"

namespace AGPEngine {
    class Entity;
    class Level;
    class SpriteRenderer;
}

namespace Xenon {

    class ScrollingRockLayer : public AGPEngine::Component {
    public:
        struct Config {
            AGPEngine::ResourceHandle<AGPEngine::Texture2D> texture{};
            std::vector<AGPEngine::Region> regions{};
            glm::vec2 viewMin{-8.0f, -6.0f};
            glm::vec2 viewMax{8.0f, 6.0f};
            float speed{2.0f};
            int count{12};
            float unitsPerPixel{1.0f};
            float sizeMultiplier{1.0f};
            uint32_t zLayer{0};
            glm::vec4 tint{1.0f};
            float respawnJitter{4.0f};
            uint32_t seed{0};
        };

        static AGPEngine::Region RegionFromPixelRect(const AGPEngine::ImageData& image, int x, int y, int width, int height);

        // Call after adding this component to an entity, typically from Level::onGameBegin().
        void init(AGPEngine::Level& level, const Config& config);
        void update(float deltaTime) override;

        [[nodiscard]] size_t getRockCount() const { return m_rocks.size(); }

    private:
        struct Rock {
            AGPEngine::Entity* entity{};
            AGPEngine::SpriteRenderer* sprite{};
            glm::vec2 halfSize{};
        };

        void pickFrame(Rock& rock);
        void placeAt(Rock& rock, float y);
        float random01();

        Config m_config{};
        glm::vec2 m_textureSize{};
        std::vector<Rock> m_rocks{};
        std::mt19937 m_rng{};
        bool m_initialized{};
    };
}

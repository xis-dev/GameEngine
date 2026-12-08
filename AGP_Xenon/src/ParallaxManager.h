#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Resources/Texture2D.h"
#include "glm/vec2.hpp"

namespace AGPEngine {
    class Entity;
    class Level;
    class SpriteRenderer;
}

namespace AGP_Xenon {

    class ParallaxManager : public AGPEngine::Component {
    public:
        struct Group {
            std::vector<AGPEngine::Region> rockVariations{};
            float speed{2.0f};
            int count{6};
            int currentUsed{0};
        };

        struct Config {
            AGPEngine::ResourceHandle<AGPEngine::Texture2D> texture{};
            std::vector<Group> groups{};
            glm::vec2 viewMin{-0.5f, -0.5f};
            glm::vec2 viewMax{0.5f, 0.5f};
            float unitsPerPixel{1.0f};
            float spawnIntervalMin{0.5f};
            float spawnIntervalMax{1.0f};
            uint32_t zLayer{1};
        };

        void init(AGPEngine::Level& level, const Config& config);
        void update(float deltaTime) override;

        [[nodiscard]] size_t getRockCount() const { return m_rocks.size(); }

    private:
        struct Rock {
            AGPEngine::Entity* entity{};
            AGPEngine::SpriteRenderer* sprite{};
            size_t groupIndex{};
            glm::vec2 halfSize{};
            bool active{};
        };

        void spawnRock();
        void deactivate(Rock& rock);

        Config m_config{};
        glm::vec2 m_textureSize{};
        std::vector<Rock> m_rocks{};
        bool m_initialized{};
        float m_spawnTimer{};
    };
}

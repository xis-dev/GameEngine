#include "include/ParallaxManager.h"

#include <iostream>
#include <stdexcept>

#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/Level.h"
#include "AGP_Engine/Core/ECS/Entity.h"

using namespace AGPEngine;

namespace AGP_Xenon {


void ParallaxManager::init(Level& level, const Config& config) {
    if (m_initialized) {
        std::cerr << "AGP_ENGINE::PARALLAX_MANAGER: Already initialized.\n";
        return;
    }

    m_config = config;

    size_t rockCount = 0;
    for (Group& group : m_config.groups) {
        group.currentUsed = 0;
        if (group.rockVariations.empty() || group.count <= 0) {
            std::cerr << "AGP_ENGINE::PARALLAX_MANAGER: Each group needs rock types and a positive capacity.\n";
            return;
        }
        rockCount += static_cast<size_t>(group.count);
    }

    auto* textureManager = Engine::GetTextureManager();
    const Texture2D* texture = textureManager ? textureManager->get(m_config.texture) : nullptr;
    if (!texture) {
        std::cerr << "AGP_ENGINE::PARALLAX_MANAGER: Texture is not loaded.\n";
        return;
    }

    const auto& image = texture->getTextureData().image;
    m_textureSize = {static_cast<float>(image.width), static_cast<float>(image.height)};
    m_textureSize = {static_cast<float>(image.width), static_cast<float>(image.height)};
    m_rocks.reserve(rockCount);

    for (size_t groupIndex = 0; groupIndex < m_config.groups.size(); ++groupIndex) {
        const Group& group = m_config.groups[groupIndex];
        for (int i = 0; i < group.count; ++i) {
            Entity* entity = level.createEntity();
            if (!entity) continue;

            auto* sprite = entity->addComponent<SpriteRenderer>();
            if (!sprite) {
                level.destroyEntity(entity);
                continue;
            }

            sprite->setTexture(m_config.texture);
            sprite->setZLayer(m_config.zLayer);
            entity->transform->setScale({0.0f, 0.0f});
            m_rocks.push_back({entity, sprite, groupIndex, {}, false});
        }
    }

    m_spawnTimer = Math::RandomRange(config.spawnIntervalMin, config.spawnIntervalMax);
    m_initialized = true;
}

void ParallaxManager::deactivate(Rock& rock) {
    rock.active = false;
    --m_config.groups[rock.groupIndex].currentUsed;
    rock.entity->transform->setScale({0.0f, 0.0f});
}

void ParallaxManager::spawnRock() {
    size_t availableGroupCount = 0;
    for (size_t groupIndex = 0; groupIndex < m_config.groups.size(); ++groupIndex) {
        if (m_config.groups[groupIndex].currentUsed < m_config.groups[groupIndex].count) {
            ++availableGroupCount;
        }
    }
    if (availableGroupCount == 0) return;

    size_t groupChoice = Math::RandomRangeInt(size_t{0}, availableGroupCount - 1);
    size_t groupIndex = 0;
    for (; groupIndex < m_config.groups.size(); ++groupIndex) {
        if (m_config.groups[groupIndex].currentUsed >= m_config.groups[groupIndex].count) continue;
        if (groupChoice == 0) break;
        --groupChoice;
    }

    Rock* rockToSpawn = nullptr;
    for (Rock& rock : m_rocks) {
        if (rock.groupIndex == groupIndex && !rock.active) {
            rockToSpawn = &rock;
            break;
        }
    }
    if (!rockToSpawn) return;

    Group& group = m_config.groups[groupIndex];
    const Region& rockType = group.rockVariations[
        Math::RandomRangeInt(size_t{0}, group.rockVariations.size() - 1)];
    rockToSpawn->sprite->setOffset(rockType.offset.x, rockType.offset.y);
    rockToSpawn->sprite->resize(rockType.scale.x, rockType.scale.y);
    rockToSpawn->halfSize = rockType.scale * m_textureSize * m_config.unitsPerPixel * 0.5f;
    rockToSpawn->entity->transform->setScale(rockToSpawn->halfSize * 2.0f);

    const float minX = m_config.viewMin.x + rockToSpawn->halfSize.x;
    const float maxX = m_config.viewMax.x - rockToSpawn->halfSize.x;
    const float x = minX <= maxX ? Math::RandomRange(minX, maxX)
                                 : (m_config.viewMin.x + m_config.viewMax.x) * 0.5f;
    rockToSpawn->entity->transform->setPosition({x, m_config.viewMax.y + rockToSpawn->halfSize.y});
    rockToSpawn->active = true;
    ++group.currentUsed;
}

void ParallaxManager::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_initialized) return;

    for (Rock& rock : m_rocks) {
        if (!rock.active || !rock.entity || !rock.entity->isAlive()) continue;

        const Group& group = m_config.groups[rock.groupIndex];
        const glm::vec2 position = rock.entity->transform->getPosition();
        const float y = position.y - group.speed * deltaTime;
        // Deactivate rocks that are offscreen
        if (y + rock.halfSize.y < m_config.viewMin.y) {
            deactivate(rock);
        } else {
            rock.entity->transform->setPosition({position.x, y});
        }
    }

    m_spawnTimer -= deltaTime;
    if (m_spawnTimer <= 0.0f) {
        spawnRock();
        m_spawnTimer = Math::RandomRange(m_config.spawnIntervalMin, m_config.spawnIntervalMax);
    }
}

}

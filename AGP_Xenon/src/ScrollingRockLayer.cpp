#include "include/ScrollingRockLayer.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/Level.h"
#include "AGP_Engine/Core/ECS/Entity.h"

using namespace AGPEngine;

namespace Xenon {

Region ScrollingRockLayer::RegionFromPixelRect(const ImageData& image, int x, int y, int width, int height) {
    if (image.width <= 0 || image.height <= 0 || x < 0 || y < 0 ||
        width <= 0 || height <= 0 || x > image.width - width || y > image.height - height) {
        throw std::invalid_argument("ScrollingRockLayer region must be a positive rectangle inside the texture.");
    }

    const float textureWidth = static_cast<float>(image.width);
    const float textureHeight = static_cast<float>(image.height);
    return {
        {static_cast<float>(x) / textureWidth,
         static_cast<float>(image.height - y - height) / textureHeight},
        {static_cast<float>(width) / textureWidth,
         static_cast<float>(height) / textureHeight}
    };
}

float ScrollingRockLayer::random01() {
    return std::uniform_real_distribution<float>(0.0f, 1.0f)(m_rng);
}

void ScrollingRockLayer::init(Level& level, const Config& config) {
    if (m_initialized) {
        std::cerr << "AGP_ENGINE::SCROLLING_ROCK_LAYER: Already initialized.\n";
        return;
    }

    m_config = config;
    if (!m_owner || m_config.regions.empty() || m_config.count <= 0 ||
        m_config.viewMin.x >= m_config.viewMax.x || m_config.viewMin.y >= m_config.viewMax.y ||
        !std::isfinite(m_config.speed) || !std::isfinite(m_config.unitsPerPixel) ||
        !std::isfinite(m_config.sizeMultiplier) || m_config.unitsPerPixel <= 0.0f ||
        m_config.sizeMultiplier <= 0.0f || !std::isfinite(m_config.respawnJitter) ||
        m_config.respawnJitter < 0.0f) {
        std::cerr << "AGP_ENGINE::SCROLLING_ROCK_LAYER: Invalid owner or configuration.\n";
        return;
    }

    auto* textureManager = Engine::GetTextureManager();
    const Texture2D* texture = textureManager ? textureManager->get(m_config.texture) : nullptr;
    if (!texture) {
        std::cerr << "AGP_ENGINE::SCROLLING_ROCK_LAYER: Texture is not loaded.\n";
        return;
    }

    const auto& image = texture->getTextureData().image;
    if (image.width <= 0 || image.height <= 0) {
        std::cerr << "AGP_ENGINE::SCROLLING_ROCK_LAYER: Texture has invalid dimensions.\n";
        return;
    }

    for (const Region& region : m_config.regions) {
        if (!std::isfinite(region.offset.x) || !std::isfinite(region.offset.y) ||
            !std::isfinite(region.scale.x) || !std::isfinite(region.scale.y) ||
            region.offset.x < 0.0f || region.offset.y < 0.0f ||
            region.scale.x <= 0.0f || region.scale.y <= 0.0f ||
            region.offset.x + region.scale.x > 1.0f || region.offset.y + region.scale.y > 1.0f) {
            std::cerr << "AGP_ENGINE::SCROLLING_ROCK_LAYER: Sprite regions must be positive rectangles inside the texture.\n";
            return;
        }
    }

    m_textureSize = {static_cast<float>(image.width), static_cast<float>(image.height)};
    m_rng.seed(m_config.seed != 0 ? m_config.seed : std::random_device{}());
    m_rocks.reserve(static_cast<size_t>(m_config.count));

    for (int i = 0; i < m_config.count; ++i) {
        Entity* entity = level.createEntity();
        if (!entity) continue;

        auto* sprite = entity->addComponent<SpriteRenderer>();
        if (!sprite) {
            level.destroyEntity(entity);
            continue;
        }

        sprite->setTexture(m_config.texture);
        sprite->setZLayer(m_config.zLayer);
        sprite->changeColor(m_config.tint);

        Rock rock{entity, sprite, {}};
        pickFrame(rock);
        const float fraction = (static_cast<float>(i) + random01()) / static_cast<float>(m_config.count);
        placeAt(rock, m_config.viewMin.y + fraction * (m_config.viewMax.y - m_config.viewMin.y));
        m_rocks.push_back(rock);
    }

    m_initialized = true;
}

void ScrollingRockLayer::pickFrame(Rock& rock) {
    std::uniform_int_distribution<size_t> pick(0, m_config.regions.size() - 1);
    const Region& region = m_config.regions[pick(m_rng)];

    rock.sprite->setOffset(region.offset.x, region.offset.y);
    rock.sprite->resize(region.scale.x, region.scale.y);

    const glm::vec2 size = region.scale * m_textureSize * m_config.unitsPerPixel * m_config.sizeMultiplier;
    rock.entity->transform->setScale(size);
    rock.halfSize = size * 0.5f;
}

void ScrollingRockLayer::placeAt(Rock& rock, float y) {
    const float x = m_config.viewMin.x + random01() * (m_config.viewMax.x - m_config.viewMin.x);
    rock.entity->transform->setPosition({x, y});
}

void ScrollingRockLayer::update(float deltaTime) {
    Component::update(deltaTime);

    const bool movingDown = m_config.speed >= 0.0f;
    const float dy = -m_config.speed * deltaTime;
    for (Rock& rock : m_rocks) {
        if (!rock.entity || !rock.entity->isAlive()) continue;

        const glm::vec2 position = rock.entity->transform->getPosition();
        const float y = position.y + dy;
        const bool leftView = movingDown ? y + rock.halfSize.y < m_config.viewMin.y
                                         : y - rock.halfSize.y > m_config.viewMax.y;
        if (!leftView) {
            rock.entity->transform->setPosition({position.x, y});
            continue;
        }

        pickFrame(rock);
        const float gap = random01() * m_config.respawnJitter;
        const float respawnY = movingDown ? m_config.viewMax.y + rock.halfSize.y + gap
                                          : m_config.viewMin.y - rock.halfSize.y - gap;
        placeAt(rock, respawnY);
    }
}

}

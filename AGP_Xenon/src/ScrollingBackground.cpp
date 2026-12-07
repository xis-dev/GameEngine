#include "include/ScrollingBackground.h"

#include <cmath>
#include <iostream>

#include <glm/common.hpp>

#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"

using namespace AGPEngine;

namespace Xenon {

void ScrollingBackground::onBegin(const Level& level) {
    Component::onBegin(level);

    m_sprite = m_owner ? m_owner->getComponent<SpriteRenderer>() : nullptr;
    if (!m_sprite) {
        std::cerr << "AGP_ENGINE::SCROLLING_BACKGROUND: Owner needs a SpriteRenderer.\n";
        return;
    }

    if (!std::isfinite(m_config.unitsPerPixel) || m_config.unitsPerPixel <= 0.0f ||
        !std::isfinite(m_config.viewSize.x) || !std::isfinite(m_config.viewSize.y) ||
        m_config.viewSize.x <= 0.0f || m_config.viewSize.y <= 0.0f ||
        !std::isfinite(m_config.center.x) || !std::isfinite(m_config.center.y) ||
        !std::isfinite(m_config.speed.x) || !std::isfinite(m_config.speed.y)) {
        std::cerr << "AGP_ENGINE::SCROLLING_BACKGROUND: Invalid configuration.\n";
        m_sprite = nullptr;
        return;
    }

    auto* textureManager = Engine::GetTextureManager();
    const Texture2D* texture = textureManager ? textureManager->get(m_config.texture) : nullptr;
    if (!texture) {
        std::cerr << "AGP_ENGINE::SCROLLING_BACKGROUND: Texture is not loaded.\n";
        m_sprite = nullptr;
        return;
    }

    const auto wraps = [](SamplerInfo::WrapType type) {
        return type == SamplerInfo::WrapType::Repeat || type == SamplerInfo::WrapType::MirroredRepeat;
    };
    const auto& sampler = texture->getSamplerInfo();
    if (!wraps(sampler.xWrap) || !wraps(sampler.yWrap)) {
        std::cerr << "AGP_ENGINE::SCROLLING_BACKGROUND: Texture sampler must repeat on both axes to tile.\n";
        m_sprite = nullptr;
        return;
    }

    const auto& image = texture->getTextureData().image;
    if (image.width <= 0 || image.height <= 0) {
        std::cerr << "AGP_ENGINE::SCROLLING_BACKGROUND: Texture has invalid dimensions.\n";
        m_sprite = nullptr;
        return;
    }

    m_tileSize = glm::vec2{static_cast<float>(image.width), static_cast<float>(image.height)} * m_config.unitsPerPixel;
    m_sprite->setTexture(m_config.texture);
    m_owner->transform->setPosition(m_config.center);
    m_owner->transform->setScale(m_config.viewSize);
    m_sprite->resize(m_config.viewSize.x / m_tileSize.x, m_config.viewSize.y / m_tileSize.y);
    m_sprite->setOffset(0.0f, 0.0f);
}

void ScrollingBackground::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_sprite) return;

    m_offset += m_config.speed * deltaTime;
    m_offset -= glm::floor(m_offset);
    m_sprite->setOffset(m_offset.x, m_offset.y);
}

}

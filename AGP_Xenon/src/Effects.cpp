//
// Created by Joni on 04/12/2026.
//

#include "include/Effects.h"

#include <cmath>
#include "include/Common.h"

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "include/ShooterLevel.h"

using namespace AGPEngine;

void Lifetime::update(float deltaTime) {
    Component::update(deltaTime);
    m_left -= deltaTime;
    if (m_left <= 0.0f) {
        m_owner->destroy();
    }
}

void ScrollingBackground::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_sprite) m_sprite = m_owner->getComponent<SpriteRenderer>();
    if (!m_sprite) return;
    m_sprite->setOffset(0.0f, std::fmod(m_sprite->getOffset().y + m_speed * deltaTime, 1.0f));
}



void ParallaxRock::update(float deltaTime) {
    Component::update(deltaTime);

    auto* transform = m_owner->transform;

    glm::vec2 position = transform->getPosition();

    // Move downwards
    position.y -= m_speed * deltaTime;

    // Has the entire rock sprite left the screen?
    if (position.y + m_halfHeight < -AGP_Xenon::worldBounds().halfH) {

        // Move it above the screen again
        position.y += 2.0f * (
            AGP_Xenon::worldBounds().halfH + m_halfHeight
        );
    }

    transform->setPosition(position);
}
//
// Created by Joni on 04/12/2026.
//

#include "include/Effects.h"

#include <cmath>

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "include/ShooterLevel.h"

using namespace AGPEngine;

void Lifetime::update(float deltaTime) {
    Component::update(deltaTime);
    m_left -= deltaTime;
    if (m_left <= 0.0f) {
        if (auto* level = ShooterLevel::Get()) level->kill(m_owner);
    }
}

void ScrollingBackground::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_sprite) m_sprite = m_owner->getComponent<SpriteRenderer>();
    if (!m_sprite) return;
    m_sprite->setOffset(0.0f, std::fmod(m_sprite->getOffset().y + m_speed * deltaTime, 1.0f));
}

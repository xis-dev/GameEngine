//
// Created by seer on 03/12/26.
//

#include "Rusher.h"

#include <cmath>
#include <iostream>
#include <utility>

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Physics/BoxCollisionShape2D.h"

void Rusher::onBegin(const AGPEngine::Level &level) {
    Enemy::onBegin(level);
}

void Rusher::setSpeed(float speed) {
    Enemy::setSpeed(speed);
    if (!m_rigidBody || !m_active) return;
    m_rigidBody->setLinearVelocity(0.0f, m_verticalDirection * std::abs(m_speed));
}

void Rusher::activate(const glm::vec2& position, float verticalVelocity) {

    Enemy::activate(position, verticalVelocity);
    auto settings = m_rigidBody->getSettings();
    settings.position = position;
    settings.linearVelocity = {0.0f, verticalVelocity};
    m_rigidBody->changeSettings(settings);
    // Going up
    m_sprite->setFlipY(verticalVelocity > 0.0f);
}

void Rusher::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_active) return;

    const float y = m_owner->transform->getPosition().y;
    const float halfSpriteHeight = m_size.y * 0.5f;
    if (y + halfSpriteHeight < -m_despawnPos.y ||
        y - halfSpriteHeight > m_despawnPos.y) {
        deactivate();
    }
}

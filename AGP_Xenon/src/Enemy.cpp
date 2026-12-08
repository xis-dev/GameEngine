//
// Created by seer on 03/12/26.
//


#include "Enemy.h"
#include <cmath>

#include "glm/geometric.hpp"

#include "Combat.h"
#include "ShooterLevel.h"
#include "Common.h"

using namespace AGPEngine;

void Enemy::onBegin(const Level& level) {
    Component::onBegin(level);
    m_body = m_owner->getComponent<RigidBody2D>();
    // Stagger first shots so a pair of Loners doesn't fire in unison
    m_fireTimer = 0.8f + Math::RandomRange(0.0f, 0.3f);
}

void Enemy::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);
    if (!m_body) return;

    m_time += deltaTime;
    const glm::vec2 pos = m_owner->transform->getPosition();
    const auto& bounds = AGP_Xenon::worldBounds();
    auto* level = ShooterLevel::Get();
    const Entity* player = level ? level->player() : nullptr;

    glm::vec2 velocity{0.0f};

    switch (m_kind) {
        case EnemyKind::Rusher: {
            velocity.y = AGP_Xenon::Tuning::RusherSpeed * m_direction;
            break;
        }
        case EnemyKind::Loner: {
            velocity.x = AGP_Xenon::Tuning::LonerSpeed * m_direction;

            m_fireTimer -= deltaTime;
            const float visibleHalfWidth = bounds.halfW - AGP_Xenon::pxToMeters(64.0f);
            if (m_fireTimer <= 0.0f && pos.y < bounds.halfH - 2.0f &&
                std::abs(pos.x) <= visibleHalfWidth) {
                fireAtPlayer();
                m_fireTimer = 1.4f;
            }
            break;
        }
    }

    m_body->setLinearVelocity(velocity.x, velocity.y);

    const float halfWidth = AGP_Xenon::pxToMeters(64.0f);
    const float halfHeight = m_kind == EnemyKind::Rusher ? AGP_Xenon::pxToMeters(32.0f)
                                                         : AGP_Xenon::pxToMeters(64.0f);
    // Remove enemies once their full sprite has cleared the viewport.
    if (level && (std::abs(pos.y) > bounds.halfH + halfHeight ||
                  std::abs(pos.x) > bounds.halfW + halfWidth)) {
        level->destroyEntity(m_owner);
    }
}

void Enemy::fireAtPlayer() const {
    auto* level = ShooterLevel::Get();
    if (!level) return;

    const glm::vec2 pos = m_owner->transform->getPosition();
    glm::vec2 direction{0.0f, -1.0f};
    if (const Entity* player = level->player()) {
        const glm::vec2 toPlayer = player->transform->getPosition() - pos;
        if (glm::length(toPlayer) > 0.001f) direction = glm::normalize(toPlayer);
    }
    const glm::vec2 velocity = direction * AGP_Xenon::Tuning::EnemyBulletSpeed;

    level->spawnEnemyBullet(pos, velocity);
}

void Enemy::onContactBegin(RigidBody2D* other) {
    Component::onContactBegin(other);
    AGP_Xenon::Combat::dispatch(m_owner, other);
}
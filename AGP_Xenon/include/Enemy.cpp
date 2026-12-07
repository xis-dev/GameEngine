//
// Created by seer on 03/12/26.
//


#include "Enemy.h"

#include <algorithm>
#include <cmath>

#include "glm/geometric.hpp"

#include "Combat.h"
#include "ShooterLevel.h"
#include "XenonCommon.h"

using namespace AGPEngine;

void Enemy::onBegin(const Level& level) {
    Component::onBegin(level);
    m_body = m_owner->getComponent<RigidBody2D>();
    // Stagger first shots so a pair of Loners doesn't fire in unison
    m_fireTimer = 0.8f + std::fmod(std::abs(m_phase), 1.0f);
}

void Enemy::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);
    if (!m_body) return;

    m_time += deltaTime;
    const glm::vec2 pos = m_owner->transform->getPosition();
    const auto& bounds = Xenon::worldBounds();
    auto* level = ShooterLevel::Get();
    const Entity* player = level ? level->player() : nullptr;

    glm::vec2 velocity{0.0f};

    switch (m_kind) {
        case EnemyKind::Drone: {
            // Velocity is the derivative of x(t) = x0 + A * (sin(w t + phase) - sin(phase)) so the drone starts at
            // the x it was spawned at and then snakes around it.
            constexpr float amplitude = 14.0f;
            constexpr float omega = 1.6f;
            velocity.x = amplitude * omega * std::cos(omega * m_time + m_phase);
            velocity.y = -9.0f;
            break;
        }
        case EnemyKind::Rusher: {
            velocity.y = -26.0f;
            // // Only steer while still above the player, otherwise it would curve back up the screen
            // if (player && pos.y > player->transform->getPosition().y + 8.0f) {
            //     const float dx = player->transform->getPosition().x - pos.x;
            //     velocity.x = std::clamp(dx * 1.5f, -10.0f, 10.0f);
            // }
            break;
        }
        case EnemyKind::Loner: {
            const float hoverY = bounds.halfH * 0.45f;
            if (!m_hovering && pos.y <= hoverY) m_hovering = true;

            if (!m_hovering) {
                velocity.y = -8.0f;
            } else {
                m_hoverTime += deltaTime;
                velocity.x = 5.0f * std::cos(m_hoverTime * 0.9f + m_phase);
                // After a while it gets bored and flies off the bottom of the screen
                velocity.y = m_hoverTime > 7.0f ? -10.0f : 0.0f;
            }

            m_fireTimer -= deltaTime;
            if (m_fireTimer <= 0.0f && pos.y < bounds.halfH - 2.0f) {
                fireAtPlayer();
                m_fireTimer = 1.4f;
            }
            break;
        }
    }

    m_body->setLinearVelocity(velocity.x, velocity.y);

    // Left the screen without being shot: remove silently (no score, no explosion)
    if (level && (pos.y < -bounds.halfH - 8.0f || std::abs(pos.x) > bounds.halfW + 14.0f)) {
        level->kill(m_owner);
    }
}

void Enemy::fireAtPlayer() {
    auto* level = ShooterLevel::Get();
    if (!level) return;

    const glm::vec2 pos = m_owner->transform->getPosition();
    glm::vec2 direction{0.0f, -1.0f};
    if (const Entity* player = level->player()) {
        const glm::vec2 toPlayer = player->transform->getPosition() - pos;
        if (glm::length(toPlayer) > 0.001f) direction = glm::normalize(toPlayer);
    }
    const glm::vec2 velocity = direction * Xenon::Tuning::EnemyBulletSpeed;

    // Never create entities directly from component updates, the level is iterating its entity list.
    level->queue([pos, velocity](ShooterLevel& l) { l.spawnEnemyBullet(pos, velocity); });
}

void Enemy::onContactBegin(RigidBody2D* other) {
    Component::onContactBegin(other);
    Xenon::Combat::dispatch(m_owner, other);
}
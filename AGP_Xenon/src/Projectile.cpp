//
// Created by Joni on 04/12/2026.
//

#include "include/Projectile.h"

#include <cmath>

#include "include/Combat.h"
#include "include/ShooterLevel.h"
#include "include/Common.h"

using namespace AGPEngine;

void Projectile::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);

    const auto& pos = m_owner->transform->getPosition();
    const auto& b = AGP_Xenon::worldBounds();
    constexpr float margin = 6.0f;
    if (std::abs(pos.x) > b.halfW + margin || std::abs(pos.y) > b.halfH + margin) {
        if (auto* level = ShooterLevel::Get()) {
            m_owner->destroy();
        }
    }
}

void Projectile::onSensorTouchBegin(AGPEngine::RigidBody2D *other) {
    Component::onSensorTouchBegin(other);
    AGP_Xenon::Combat::dispatch(m_owner, other);
}

void Projectile::onContactBegin(AGPEngine::RigidBody2D *other) {
    Component::onContactBegin(other);
    AGP_Xenon::Combat::dispatch(m_owner, other);
}

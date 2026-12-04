//
// Created by Joni on 04/12/2026.
//

#include "include/Pickup.h"

#include "include/Combat.h"
#include "include/ShooterLevel.h"
#include "include/XenonCommon.h"

using namespace AGPEngine;

void Pickup::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);
    if (m_owner->transform->getPosition().y < -Xenon::worldBounds().halfH - 6.0f) {
        if (auto* level = ShooterLevel::Get()) level->kill(m_owner);
    }
}

void Pickup::onContactBegin(RigidBody2D* other) {
    Component::onContactBegin(other);
    Xenon::Combat::dispatch(m_owner, other);
}
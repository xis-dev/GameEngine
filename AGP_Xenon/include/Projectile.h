//
// Created by Joni on 04/12/2026.
//

#pragma once

#ifndef AGP_XENON_PROJECTILE_H
#define AGP_XENON_PROJECTILE_H

#endif //AGP_XENON_PROJECTILE_H



#include "AGP_Engine/Core/ECS/Components/Component.h"

// A bullet. The body (velocity, collider) is set up by ShooterLevel::spawnPlayerBullet / spawnEnemyBullet,
// this component carries the gameplay data and cleans the bullet up once it leaves the screen.
class Projectile : public AGPEngine::Component {


public:
    Projectile(float damage, bool fromPlayer, bool pierce = false) : damage(damage), fromPlayer(fromPlayer), pierce(pierce) {}

    void fixedUpdate(float deltaTime) override;
    void onSensorTouchBegin(AGPEngine::RigidBody2D *other) override;
    void onContactBegin(AGPEngine::RigidBody2D* other) override;

    float damage{10.0f};
    bool fromPlayer{true};
    // A piercing bullet is not destroyed by the thing it hits
    bool pierce{false};
};
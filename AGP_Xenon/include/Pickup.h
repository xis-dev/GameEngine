//
// Created by Joni on 04/12/2026.
//

#ifndef AGP_XENON_PICKUP_H
#define AGP_XENON_PICKUP_H

#endif //AGP_XENON_PICKUP_H


#pragma once

#include "AGP_Engine/Core/ECS/Components/Component.h"

enum class PickupType {
    Weapon,  // weapon level
    Shield,  // ship shield
    Speed,   // ship speed
    Life,    // extra life
    Score,   // points
    Invuln,  // temporary invulnerability
};

// Falls down the screen, gets collected when the player touches it (see Combat::dispatch).
class Pickup : public AGPEngine::Component {


public:
    explicit Pickup(PickupType type) : type(type) {}

    void fixedUpdate(float deltaTime) override;
    void onContactBegin(AGPEngine::RigidBody2D* other) override;

    PickupType type;
};


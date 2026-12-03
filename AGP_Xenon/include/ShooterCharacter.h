#pragma once
#include "AGP_Engine/Core/ECS/Components/Component.h"

class ShooterCharacter: public AGPEngine::Component {
    void onBegin(const AGPEngine::Level &level) override;;
    void update(float deltaTime) override;

    float m_speed = 0.5f;
    AGPEngine::RigidBody2D* m_rigidBody{nullptr};
};
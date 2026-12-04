#pragma once
#include <memory>

#include "AGP_Engine/Core/ECS/Components/Component.h"

#include "AGP_Engine/Core/ECS/Components/Animator.h"


namespace AGPEngine {
    class SpriteRenderer;
}

class ShooterCharacter: public AGPEngine::Component {
public:
    void onBegin(const AGPEngine::Level &level) override;
    void update(float deltaTime) override;
    void fixedUpdate(float deltaTime) override;

    float m_speed = 10.0f;
    AGPEngine::RigidBody2D* m_rigidBody{nullptr};
    AGPEngine::SpriteRenderer* m_spriteRenderer{nullptr};
    AGPEngine::Animator* m_animator{nullptr};

    // Animation clips
    std::shared_ptr<AGPEngine::Animation> m_leftAnim{};
    std::shared_ptr<AGPEngine::Animation> m_rightAnim{};
};

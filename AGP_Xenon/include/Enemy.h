#pragma once
#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Utility/Delegate.h"

#include "Health.h"
#include "glm/vec2.hpp"

namespace AGPEngine {
    struct Animation;
    class SpriteRenderer;
    class Animator;
}

class Enemy: public AGPEngine::Component
{
    public:
    void onBegin(const AGPEngine::Level &level) override;
    void update(float deltaTime) override;
    void onContactBegin(AGPEngine::RigidBody2D *other) override;

    virtual void configure(std::shared_ptr<const AGPEngine::Animation> idleAnim,
                           std::shared_ptr<const AGPEngine::Animation> deathAnim,
                           const glm::vec2& size, const glm::vec2& despawnPos);

    virtual void activate(const glm::vec2& position, float velocityWeight);
    virtual void deactivate();

    virtual void setSpeed(float speed);

    virtual void setDespawnPos(const glm::vec2& despawnPos);

protected:

    Health* m_health{};
    AGPEngine::SpriteRenderer* m_sprite{};
    AGPEngine::RigidBody2D* m_rigidBody{};
    AGPEngine::Animator* m_animator{};
    std::shared_ptr<const AGPEngine::Animation> m_idleAnimation{};
    std::shared_ptr<const AGPEngine::Animation> m_deathAnimation{};
    //std::shared_ptr<const AGPEngine::Animation> m_deathAnimation{};
    float m_speed{};
    glm::vec2 m_size{};

    glm::vec2 m_despawnPos{};
    bool m_active{};
    bool m_dying{};

    virtual void onDeath();
};

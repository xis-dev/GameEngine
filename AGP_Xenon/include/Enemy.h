#pragma once
#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Utility/Delegate.h"

#include "Health.h"
#include "glm/vec2.hpp"

#include <functional>

namespace AGPEngine {
    struct Animation;
    class SpriteRenderer;
    class Animator;
}

class Enemy: public AGPEngine::Component
{
    public:
    void onBegin(const AGPEngine::Level &level) override;
    void onSensorTouchBegin(AGPEngine::RigidBody2D *other) override;

    virtual void configure(std::shared_ptr<const AGPEngine::Animation> idleAnim,
                           const glm::vec2& size, const glm::vec2& despawnPos);
    void setDeathEffectHandler(
        std::function<void(const glm::vec2&, const glm::vec2&)> handler);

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
    std::function<void(const glm::vec2&, const glm::vec2&)> m_deathEffectHandler{};
    float m_speed{};
    glm::vec2 m_size{};

    glm::vec2 m_despawnPos{};
    bool m_active{};

    virtual void onDeath();
};

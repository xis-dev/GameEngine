#pragma once
#pragma once

#include <memory>

#include "AGP_Engine/Core/ECS/Components/Component.h"

#include "AGP_Engine/Core/ECS/Components/Animator.h"

class Health;

namespace AGPEngine {
    class SpriteRenderer;
}

// The player's ship: movement (WASD / arrow keys), banking animation and shooting (Space / J / Left Ctrl, hold to fire).
class ShooterCharacter: public AGPEngine::Component {
public:
    void onBegin(const AGPEngine::Level &level) override;
    void update(float deltaTime) override;
    void fixedUpdate(float deltaTime) override;
    void onSensorTouchBegin(AGPEngine::RigidBody2D* other) override;
    void onContactBegin(AGPEngine::RigidBody2D* other) override;

    // Pickups
    void upgradeWeapon();
    void addSpeed();

    [[nodiscard]] int weaponLevel() const { return m_weaponLevel; }
    [[nodiscard]] Health* health() const { return m_health; }

    // World units / second
    float m_speed = 30.0f;
    AGPEngine::RigidBody2D* m_rigidBody{nullptr};
    AGPEngine::SpriteRenderer* m_spriteRenderer{nullptr};

private:
    void fire();
    void setBankFrame(int frame);

    Health* m_health{nullptr};
    std::shared_ptr<const AGPEngine::SpriteSheet> m_sheet{};

    int m_weaponLevel{1};
    float m_speedMultiplier{1.0f};
    float m_fireCooldown{0.0f};
    float m_bank{0.0f};
    int m_bankFrame{-1};
};

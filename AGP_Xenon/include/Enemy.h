#pragma once

#include "AGP_Engine/Core/ECS/Components/Component.h"

enum class EnemyKind {
    Drone,
    Rusher,
    Loner,
};

// Movement + shooting behaviour. Sprite, collider and Health are added by ShooterLevel::spawnEnemy.
class Enemy : public AGPEngine::Component {
public:
    // `phase` offsets the sine wave so formations can cross each other
    explicit Enemy(EnemyKind kind, float phase = 0.0f) : m_kind(kind), m_phase(phase) {}

    void onBegin(const AGPEngine::Level& level) override;
    void fixedUpdate(float deltaTime) override;
    void onContactBegin(AGPEngine::RigidBody2D* other) override;

    [[nodiscard]] EnemyKind kind() const { return m_kind; }

private:
    void fireAtPlayer();

    EnemyKind m_kind;
    float m_phase{0.0f};
    float m_time{0.0f};
    float m_fireTimer{1.0f};
    float m_hoverTime{0.0f};
    bool m_hovering{false};
    AGPEngine::RigidBody2D* m_body{nullptr};
};
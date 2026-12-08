#pragma once

#include "AGP_Engine/Core/ECS/Components/Component.h"

enum class EnemyKind {
    Rusher,
    Loner,
};

// Movement + shooting behaviour. Sprite, collider and Health are added by ShooterLevel::spawnEnemy.
class Enemy : public AGPEngine::Component {
public:
    Enemy(EnemyKind kind, float direction) : m_kind(kind), m_direction(direction) {}

    void onBegin(const AGPEngine::Level& level) override;
    void fixedUpdate(float deltaTime) override;


    void onContactBegin(AGPEngine::RigidBody2D* other) override;

    [[nodiscard]] EnemyKind getKind() const { return m_kind; }

private:
    void fireAtPlayer() const;

    EnemyKind m_kind;
    float m_direction;
    float m_time{0.0f};
    float m_fireTimer{1.0f};
    AGPEngine::RigidBody2D* m_body{nullptr};
};
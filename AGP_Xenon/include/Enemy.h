#pragma once
#include "AGP_Engine/Core/ECS/Components/Component.h"

class Health: public AGPEngine::Component
{
    float m_health{};
    float m_maxHealth{};
};

class Enemy: public AGPEngine::Component
{
    float m_speed{};
    void onContactBegin(AGPEngine::RigidBody2D *other) override;
};

inline void Enemy::onContactBegin(AGPEngine::RigidBody2D *other) {
    Component::onContactBegin(other);
}

class LonerEnemy: public Enemy
{

};

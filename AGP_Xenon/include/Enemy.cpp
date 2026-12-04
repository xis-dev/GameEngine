//
// Created by seer on 03/12/26.
//

#include "Enemy.h"

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Physics/BoxCollisionShape2D.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"

void Enemy::onBegin(const AGPEngine::Level &level) {
    Component::onBegin(level);
    m_health = m_owner->addComponent<Health>();
    m_health->setHealth(100);
    m_health->OnDeath.bindFunction(this, &Enemy::onDeath);
    m_rigidBody = m_owner->addComponent<AGPEngine::RigidBody2D>();
    m_sprite = m_owner->getComponent<AGPEngine::SpriteRenderer>();
    m_animator = m_owner->getComponent<AGPEngine::Animator>();
    if (!m_rigidBody || !m_sprite || !m_animator) {
        std::cerr << "XENON::RUSHER: Missing sprite, animator, animation, or rigid body.\n";
        return;
    }

    auto settings = m_rigidBody->getSettings();
    settings.type = AGPEngine::RigidBody2D::BodyType::Kinematic;
    settings.gravityScale = 0.0f;
    settings.linearVelocity = {};
    m_rigidBody->changeSettings(settings);

    auto* shape = m_rigidBody->setCollisionShape<AGPEngine::BoxCollisionShape2D>(0.5f, 0.5f);
    if (!shape) {
        std::cerr << "XENON::RUSHER: Failed to create collision shape.\n";
        return;
    }
    auto collisionSettings = m_rigidBody->getCollisionSettings();
    collisionSettings.isSensor = true;
    collisionSettings.enableSensorEvents = true;
    collisionSettings.collisionFilter.layer = AGPEngine::CollisionLayer::Enemy;
    collisionSettings.collisionFilter.collidesWith =
        AGPEngine::CollisionLayer::Player | AGPEngine::CollisionLayer::PlayerProjectile;
    m_rigidBody->changeCollisionSettings(collisionSettings);

    m_sprite->setZLayer(2);
    m_sprite->resize(1.0f, 1.0f);
    m_owner->transform->setScale({0.0f, 0.0f});
    deactivate();
}

void Enemy::onSensorTouchBegin(AGPEngine::RigidBody2D *other) {
    Component::onSensorTouchBegin(other);
    if (!m_active || !other || !m_health) return;
    m_health->takeDamage(100);
}

void Enemy::configure(std::shared_ptr<const AGPEngine::Animation> idleAnim,
                      const glm::vec2 &size, const glm::vec2 &despawnPos) {
    m_idleAnimation = std::move(idleAnim);
    m_size = size;
    auto* shape = m_rigidBody->setCollisionShape<AGPEngine::BoxCollisionShape2D>(
        m_size.x * 0.5f, m_size.y * 0.5f);
    if (!shape) {
        std::cerr << "XENON::RUSHER: Failed to create collision shape.\n";
        return;
    }
    m_despawnPos = despawnPos;
    m_animator->play(m_idleAnimation, true);
}

void Enemy::setDeathEffectHandler(
    std::function<void(const glm::vec2&, const glm::vec2&)> handler) {
    m_deathEffectHandler = std::move(handler);
}

void Enemy::activate(const glm::vec2 &position, float velocityWeight) {
    if (!m_rigidBody || !m_sprite || !m_animator || !m_rigidBody->getCollisionShape()) return;

    m_health->setHealth(100.0f);
    m_speed = std::abs(velocityWeight);
    m_active = true;
    m_owner->transform->setScale(m_size);
    m_owner->transform->setPosition(position);
    auto collisionSettings = m_rigidBody->getCollisionSettings();
    collisionSettings.collisionFilter.collidesWith =
        AGPEngine::CollisionLayer::Player | AGPEngine::CollisionLayer::PlayerProjectile;
    m_rigidBody->changeCollisionSettings(collisionSettings);
    m_animator->play(m_idleAnimation, true);
}

void Enemy::deactivate() {
    if (!m_rigidBody || !m_owner) return;

    m_active = false;
    m_rigidBody->setLinearVelocity(0.0f, 0.0f);
    auto collisionSettings = m_rigidBody->getCollisionSettings();
    collisionSettings.collisionFilter.collidesWith = AGPEngine::CollisionLayerMask::None();
    m_rigidBody->changeCollisionSettings(collisionSettings);
    m_owner->transform->setScale({0.0f, 0.0f});
}

void Enemy::setSpeed(float speed) {
    m_speed = speed;
}

void Enemy::setDespawnPos(const glm::vec2 &despawnPos) {
    m_despawnPos = despawnPos;
}

void Enemy::onDeath() {
    if (!m_active) return;
    if (m_deathEffectHandler) {
        m_deathEffectHandler(m_owner->transform->getPosition(), m_size);
    }
    deactivate();
}

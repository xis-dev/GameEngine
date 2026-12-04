//
// Created by seer on 03/12/26.
//

#include "Enemy.h"

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Physics/BoxCollisionShape2D.h"
#include "AGP_Engine/Physics/CollisionShape2D.h"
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

    auto boxShape = AGPEngine::BoxCollisionShape2D(0.5f, 0.5f);
    auto shapeSettings = boxShape.getSettings();
    shapeSettings.enableContactEvents = true;
    boxShape.changeSettings(shapeSettings);
    auto* shape = m_rigidBody->setCollisionShape<AGPEngine::BoxCollisionShape2D>(0.5f, 0.5f);
    if (!shape) {
        std::cerr << "XENON::RUSHER: Failed to create collision shape.\n";
        return;
    }
    shape->setCollisionLayer(AGPEngine::CollisionLayer::Enemy);
    shape->setCollidesWith(AGPEngine::CollisionLayer::Player |
                           AGPEngine::CollisionLayer::PlayerProjectile);

    m_sprite->setZLayer(2);
    m_sprite->resize(1.0f, 1.0f);
    m_owner->transform->setScale({0.0f, 0.0f});
    m_animator->play(m_idleAnimation, true);
    deactivate();
}

void Enemy::update(float deltaTime) {
    Component::update(deltaTime);
    if (m_dying && m_animator && !m_animator->isPlaying()) {
        deactivate();
    }
}

void Enemy::onContactBegin(AGPEngine::RigidBody2D *other) {
    Component::onContactBegin(other);
    m_health->takeDamage(100);
}

void Enemy::configure(std::shared_ptr<const AGPEngine::Animation> idleAnim, std::shared_ptr<const AGPEngine::Animation> deathAnim,
                      const glm::vec2 &size, const glm::vec2 &despawnPos) {
    m_idleAnimation = std::move(idleAnim);
    m_deathAnimation = std::move(deathAnim);
    m_size = size;
    auto* shape = m_rigidBody->setCollisionShape<AGPEngine::BoxCollisionShape2D>(
        m_size.x * 0.5f, m_size.y * 0.5f);
    if (!shape) {
        std::cerr << "XENON::RUSHER: Failed to create collision shape.\n";
        return;
    }
    shape->setCollisionLayer(AGPEngine::CollisionLayer::Enemy);
    shape->setCollidesWith(AGPEngine::CollisionLayer::Player |
                           AGPEngine::CollisionLayer::PlayerProjectile);
    m_despawnPos = despawnPos;
}

void Enemy::activate(const glm::vec2 &position, float velocityWeight) {
    if (!m_rigidBody || !m_sprite || !m_animator || !m_rigidBody->getCollisionShape()) return;

    m_health->setHealth(100.0f);
    m_speed = std::abs(velocityWeight);
    m_active = true;
    m_dying = false;
    m_owner->transform->setScale(m_size);
    m_owner->transform->setPosition(position);
    m_rigidBody->getCollisionShape()->setCollidesWith(
        AGPEngine::CollisionLayer::Player | AGPEngine::CollisionLayer::PlayerProjectile);
    m_animator->play(m_idleAnimation, true);
}

void Enemy::deactivate() {
    if (!m_rigidBody || !m_owner) return;

    m_active = false;
    m_dying = false;
    m_rigidBody->setLinearVelocity(0.0f, 0.0f);
    if (auto* shape = m_rigidBody->getCollisionShape()) {
        shape->setCollidesWith(AGPEngine::CollisionLayerMask::None());
    }
    m_owner->transform->setScale({0.0f, 0.0f});
}

void Enemy::setSpeed(float speed) {
    m_speed = speed;
}

void Enemy::setDespawnPos(const glm::vec2 &despawnPos) {
    m_despawnPos = despawnPos;
}

void Enemy::onDeath() {
    std::cout << "Enemy died" << std::endl;
    m_dying = true;
    m_rigidBody->setLinearVelocity(0.0f, 0.0f);
    if (auto* shape = m_rigidBody->getCollisionShape()) {
        shape->setCollidesWith(AGPEngine::CollisionLayerMask::None());
    }
    m_animator->play(m_deathAnimation, false);
}

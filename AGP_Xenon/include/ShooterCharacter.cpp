//
// Created by seer on 03/12/26.
//

#include "ShooterCharacter.h"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Physics/BoxCollisionShape2D.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Input/InputManager.h"

using namespace AGPEngine;
void ShooterCharacter::onBegin(const Level &level) {
    Component::onBegin(level);
    m_owner->transform->setScale({2.5f, 2.5f});
    m_spriteRenderer = m_owner->addComponent<SpriteRenderer>();
    if ((m_rigidBody = m_owner->addComponent<RigidBody2D>())) {
        m_rigidBody->changeBodyType(RigidBody2D::BodyType::Kinematic);
        m_rigidBody->setCollisionShape<BoxCollisionShape2D>(m_owner->transform->getScale().x * 0.5f, m_owner->transform->getScale().y * 0.5f);
        auto collisionSettings = m_rigidBody->getCollisionSettings();
        collisionSettings.enableContactEvents = true;
        collisionSettings.enableSensorEvents = true;
        collisionSettings.collisionFilter.layer = CollisionLayer::Player;
        collisionSettings.collisionFilter.collidesWith =
            CollisionLayer::World | CollisionLayer::Enemy | CollisionLayer::EnemyProjectile;
        m_rigidBody->changeCollisionSettings(collisionSettings);
    }
    m_animator = m_owner->addComponent<Animator>(m_spriteRenderer);

    auto idleSheet = SpriteSheet::Create(
        Engine::GetTextureManager()->getHandle("playerIdle"),
        7, 1);

    m_leftAnim = std::make_shared<Animation>(
    Animation{
        .sheet = idleSheet,
        .frames = {3,2,1,0},
        .fps = 1.0f,
        .loop = false
    });

    m_rightAnim = std::make_shared<Animation>(
    Animation{
        .sheet = idleSheet,
        .frames = {3,4,5,6},
        .fps = 1.0f,
        .loop = false
    });


    auto& inputM = Engine::GetInputManager();
    inputM.addAxis("Horizontal", Key::A, Key::D);
}

void ShooterCharacter::update(float deltaTime) {
    Component::update(deltaTime);
}

void ShooterCharacter::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);
    auto xWeight = Engine::GetInputManager().getAxis("Horizontal");
    xWeight *= m_speed * deltaTime;
    m_rigidBody->setLinearVelocity(xWeight, 0.0f);
    if (xWeight != 0) {
        m_animator->play(xWeight > 0.0f ? m_rightAnim : m_leftAnim);
    }
    else {
        m_animator->pauseOnAnimFrame(3);
    }
}

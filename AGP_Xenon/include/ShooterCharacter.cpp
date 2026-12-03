//
// Created by seer on 03/12/26.
//

#include "ShooterCharacter.h"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Core/ECS/Components/BoxCollider2D.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Input/InputManager.h"

using namespace AGPEngine;
void ShooterCharacter::onBegin(const Level &level) {
    Component::onBegin(level);
    m_spriteRenderer = m_owner->addComponent<SpriteRenderer>(Engine::GetTextureManager()->getHandle("shooterBackground"));
    m_owner->addComponent<BoxCollider2D>(2.5f, 2.5f);
    if ((m_rigidBody = m_owner->addComponent<RigidBody2D>())) {
        m_rigidBody->changeBodyType(RigidBody2D::BodyType::Kinematic);
    }
    m_animator = m_owner->addComponent<Animator>(m_spriteRenderer);

    auto idleSheet = SpriteSheet::Create(
        Engine::GetTextureManager()->getHandle("playerIdle"),
        7, 1);

    m_idleAnim = std::make_shared<Animation>(
    Animation{
        .sheet = idleSheet,
        .frames = {0,1,2,3,4,5,6,5,4,3,2,1},
        .fps = 0.75f,
        .loop = true
    });

    m_animator->play(m_idleAnim);

    auto& inputM = Engine::GetInputManager();
    inputM.addAxis("Horizontal", Key::A, Key::D);
    m_owner->transform->setScale({5.0f, 5.0f});
}

void ShooterCharacter::update(float deltaTime) {
    Component::update(deltaTime);
}

void ShooterCharacter::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);
    auto xWeight = Engine::GetInputManager().getAxis("Horizontal");
    std::cerr << xWeight << "\n";
    xWeight *= 5.0f * deltaTime;
    m_rigidBody->setLinearVelocity(xWeight, 0.0f);
}

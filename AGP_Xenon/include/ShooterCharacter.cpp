//
// Created by seer on 03/12/26.
//

#include "ShooterCharacter.h"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Input/InputManager.h"

void ShooterCharacter::onBegin(const AGPEngine::Level &level) {
    Component::onBegin(level);

    m_rigidBody = m_owner->getComponent<AGPEngine::RigidBody2D>();
    if (!m_rigidBody) {
        std::cerr << "ShooterCharacter::onBegin: RigidBody2D component not found" << std::endl;
        return;
    }

    auto& inputM = AGPEngine::Engine::GetInputManager();
    inputM.addAxis("Horizontal", AGPEngine::Key::A, AGPEngine::Key::D);
    m_owner->transform->setScale({5.0f, 5.0f});
}

void ShooterCharacter::update(float deltaTime) {
    Component::update(deltaTime);
    // Positive weight if s
    auto xWeight = AGPEngine::Engine::GetInputManager().getAxis("Horizontal");
    std::cerr << xWeight << "\n";
    xWeight *= 5.0f * deltaTime;
    m_rigidBody->setLinearVelocity(xWeight, 0.0f);
}

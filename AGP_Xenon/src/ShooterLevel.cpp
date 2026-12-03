//
// Created by seer on 03/12/26.
//

#include "../include/ShooterLevel.h"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Components/BoxCollider2D.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "include/ShooterCharacter.h"

void ShooterLevel::onGameBegin() {
    Level::onGameBegin();
    background = createEntity();
    auto winSize = AGPEngine::Engine::GetWindow()->getSize();
    background->transform->setScale({AGPEngine::PhysicsWorld2D::Units::toMeters(winSize.first),
        AGPEngine::PhysicsWorld2D::Units::toMeters(winSize.second)});
    auto* sR = background->addComponent<AGPEngine::SpriteRenderer>(AGPEngine::Engine::GetTextureManager()->getHandle("shooterBackground"));
    sR->setZLayer(1);

    auto* ship = createEntity("PlayerShip");
    ship->addComponent<AGPEngine::SpriteRenderer>(AGPEngine::Engine::GetTextureManager()->getHandle("shooterBackground"));
    ship->addComponent<AGPEngine::BoxCollider2D>(2.5f, 2.5f);
    ship->addComponent<AGPEngine::RigidBody2D>()->changeBodyType(AGPEngine::RigidBody2D::BodyType::Kinematic);
    ship->addComponent<ShooterCharacter>();

    if (!background) return;
}

void ShooterLevel::onUpdate(float deltaTime) {
    Level::onUpdate(deltaTime);


}

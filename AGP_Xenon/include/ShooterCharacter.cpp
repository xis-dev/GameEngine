//
// Created by seer on 03/12/26.
//

#include "ShooterCharacter.h"

#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>

#include "glm/geometric.hpp"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Input/InputManager.h"

#include "Combat.h"
#include "Health.h"
#include "ShooterLevel.h"
#include "Common.h"

using namespace AGPEngine;
using namespace AGP_Xenon;

namespace {
    // Ship1.bmp is 7 banking frames: 3 is flying straight
    constexpr bool LowFramesAreLeft = true;
}

void ShooterCharacter::onBegin(const Level &level) {
    Component::onBegin(level);

    auto handle = Engine::GetTextureManager()->getHandle(Tex::Ship);
    m_spriteRenderer = m_owner->addComponent<SpriteRenderer>(handle);
    m_sheet = SpriteSheet::Create(handle, 7, 1);
    setBankFrame(3);

    m_speed = Tuning::PlayerSpeed;

    m_health = m_owner->addComponent<Health>(Tuning::PlayerHP);
    m_health->OnDeath.bind([] {
        if (auto* shooterLevel = ShooterLevel::Get()) shooterLevel->onPlayerDied();
    });

    // Kinematic body that we steer with velocity. Hitbox is smaller than the sprite, like in the arcade original.
    // The transform position was set by ShooterLevel::spawnPlayer before this component was added.
    m_rigidBody = addBodyWithBox(m_owner, RigidBody2D::BodyType::Kinematic, {0.9f, 1.2f}, Layer::Player,
                      Layer::World | Layer::Enemy | Layer::EnemyProjectile | Layer::Default,
                      {0.0f, 0.0f}, false, true);

    auto& inputM = Engine::GetInputManager();
    inputM.addAxis("Horizontal", Key::A, Key::D);
    inputM.addAxis("Vertical", Key::S, Key::W);
    m_owner->transform->setScale({pxToMeters(64), pxToMeters(64)});
}

void ShooterCharacter::update(float deltaTime) {
    Component::update(deltaTime);
}

void ShooterCharacter::fixedUpdate(float deltaTime) {
    Component::fixedUpdate(deltaTime);
    if (!m_rigidBody) return;

    auto& input = Engine::GetInputManager();
    const float ax = std::clamp(input.getAxis("Horizontal") + input.getAxis(Key::Left, Key::Right), -1.0f, 1.0f);
    const float ay = std::clamp(input.getAxis("Vertical") + input.getAxis(Key::Down, Key::Up), -1.0f, 1.0f);

    glm::vec2 direction{ax, ay};
    if (glm::length(direction) > 1.0f) direction = glm::normalize(direction);
    glm::vec2 velocity = direction * m_speed * m_speedMultiplier;

    // Keep the ship on screen: stop pushing outwards once we are at the edge
    const auto& bounds = worldBounds();
    const glm::vec2 pos = m_owner->transform->getPosition();
    const float limitX = bounds.halfW - 5.0f;
    const float limitBottom = -bounds.halfH + 5.0f;
    const float limitTop = bounds.halfH - 8.0f;
    if ((pos.x >= limitX && velocity.x > 0.0f) || (pos.x <= -limitX && velocity.x < 0.0f)) velocity.x = 0.0f;
    if ((pos.y >= limitTop && velocity.y > 0.0f) || (pos.y <= limitBottom && velocity.y < 0.0f)) velocity.y = 0.0f;
    m_rigidBody->setLinearVelocity(velocity.x, velocity.y);

    // Lean into the turn
    m_bank += (ax - m_bank) * std::min(1.0f, deltaTime * 10.0f);
    int frame = 3 + static_cast<int>(std::lround(m_bank * 3.0f));
    setBankFrame(std::clamp(frame, 0, 6));

    m_fireCooldown -= deltaTime;
    // TODO: Add gamepad input
    const bool wantsFire = input.isKeyDown(Key::Space) ;
    if (wantsFire && m_fireCooldown <= 0.0f) {
        fire();
        m_fireCooldown = Tuning::PlayerFireInterval;
    }
}

void ShooterCharacter::fire() {
    auto* level = ShooterLevel::Get();
    if (!level) return;

    const glm::vec2 pos = m_owner->transform->getPosition();
    const float speed = Tuning::PlayerBulletSpeed;

    // (offset from the ship and velocity)
    std::pair<glm::vec2, glm::vec2> shot = {{0.0f, 4.0f}, {0.0f, speed}};

    level->spawnPlayerBullet(pos + shot.first, shot.second, Tuning::PlayerBulletDamage);
}

void ShooterCharacter::setBankFrame(int frame) {
    if (!m_sheet || !m_spriteRenderer || frame == m_bankFrame) return;
    m_bankFrame = frame;
    const auto& region = m_sheet->frames[static_cast<size_t>(frame)];
    m_spriteRenderer->setOffset(region.offset.x, region.offset.y);
    m_spriteRenderer->resize(region.scale.x, region.scale.y);
}

void ShooterCharacter::upgradeWeapon() {
    m_weaponLevel = std::min(m_weaponLevel + 1, Tuning::PlayerMaxWeapon);
}

void ShooterCharacter::addSpeed() {
    m_speedMultiplier = std::min(m_speedMultiplier + 0.12f, 1.6f);
}

void ShooterCharacter::onSensorTouchBegin(RigidBody2D* other) {
    Component::onSensorTouchBegin(other);
    Combat::dispatch(m_owner, other);
}

void ShooterCharacter::onContactBegin(RigidBody2D* other) {
    Component::onContactBegin(other);
    Combat::dispatch(m_owner, other);
}

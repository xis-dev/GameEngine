#include "../include/ShooterLevel.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <iostream>
#include <numbers>

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "include/Effects.h"
#include "include/Health.h"
#include "include/Projectile.h"
#include "include/ShooterCharacter.h"
#include "include/Common.h"

using namespace AGPEngine;
using namespace AGP_Xenon;

ShooterLevel* ShooterLevel::Instance = nullptr;

ShooterLevel::ShooterLevel() {
    // Top down shooter: nothing falls. (Default Box2D gravity is (0, -10).)
    m_physicsWorldDescriptor.gravity = {0.0f, 0.0f};
    m_lives = Tuning::StartingLives;
}

ShooterLevel::~ShooterLevel() {
    if (Instance == this) Instance = nullptr;
}

void ShooterLevel::onGameBegin() {
    Level::onGameBegin();
    Instance = this;

    int pixelWidth{};
    int pixelHeight{};
    Engine::GetWindow()->getPixelSize(pixelWidth, pixelHeight);
    auto& bounds = worldBounds();
    bounds.halfW = PhysicsWorld2D::Units::toMeters(static_cast<float>(pixelWidth)) * 0.5f;
    bounds.halfH = PhysicsWorld2D::Units::toMeters(static_cast<float>(pixelHeight)) * 0.5f;

    constexpr float wallHalfThickness = 0.5f;
    const float playerHalfWidth = pxToMeters(64.0f);
    for (const float side : {-1.0f, 1.0f}) {
        auto* wall = createEntity();
        wall->transform->setPosition({side * (bounds.halfW - playerHalfWidth + wallHalfThickness),
                                      0.0f});
        auto* body = addBodyWithBox(wall, RigidBody2D::BodyType::Dynamic,
                                    {wallHalfThickness, bounds.halfH + 10.0f},
                                    Layer::World, Layer::Player);
        auto settings = body->getSettings();
        settings.motionLocks.linearX = true;
        settings.motionLocks.linearY = true;
        body->changeSettings(settings);
    }

    background = createEntity("background");
    // The quad is 1x1 units, so scale is the full size
    background->transform->setScale({bounds.halfW * 2.0f, bounds.halfH * 2.0f});
    auto* sR = background->addComponent<SpriteRenderer>(Engine::GetTextureManager()->getHandle(Tex::Background));
    sR->setZLayer(15);
    background->addComponent<ScrollingBackground>(Tuning::BackgroundScroll);

    m_score = 0;
    m_lives = Tuning::StartingLives;
    m_difficulty = Tuning::MinDifficulty;
    m_spawnTimer = Tuning::MaxSpawnTimer;
    spawnPlayer(false);

    std::cout << "Xenon: WASD / arrows to move, hold SPACE to shoot.\n";
}

void ShooterLevel::onUpdate(float deltaTime) {
    Level::onUpdate(deltaTime);
    if (m_explosion && m_explosion->isAlive()) {
        if (const auto* animator = m_explosion->getComponent<Animator>(); animator && !animator->isPlaying()) {
            m_explosion->transform->setScale({0.0f, 0.0f});
        }
    }
}

void ShooterLevel::fixedUpdate(float deltaTime) {
    // Physics step, contact callbacks, then every entity's fixedUpdate
    Level::fixedUpdate(deltaTime);

    // Nothing is iterating the entity list from here on, so spawning is safe
    gameDirector(deltaTime);
    flushSchedule(deltaTime);
}


void ShooterLevel::schedule(float delaySeconds, std::function<void(ShooterLevel&)> action) {
    m_scheduled.push_back({delaySeconds, std::move(action)});
}

void ShooterLevel::flushSchedule(float deltaTime) {
    // Scheduled actions that came due
    std::vector<std::function<void(ShooterLevel&)>> due;
    for (auto& s : m_scheduled) {
        s.timeLeft -= deltaTime;
    }
    for (auto it = m_scheduled.begin(); it != m_scheduled.end();) {
        if (it->timeLeft <= 0.0f) {
            due.push_back(std::move(it->action));
            it = m_scheduled.erase(it);
        } else {
            ++it;
        }
    }

    for (auto& action : due) m_queue.push_back(std::move(action));

    // Actions may queue more actions, so swap out the list before running it
    while (!m_queue.empty()) {
        auto actions = std::move(m_queue);
        m_queue.clear();
        for (auto& action : actions) action(*this);
    }
}

Entity* ShooterLevel::spawnPlayer(bool invulnerable) {
    auto* ship = createEntity();
    const auto& bounds = worldBounds();
    ship->transform->setPosition({0.0f, -bounds.halfH * 0.65f});
    auto* character = ship->addComponent<ShooterCharacter>();
    if (invulnerable && character && character->health()) {
        character->health()->setInvulnerable(Tuning::RespawnInvuln);
    }
    m_player = ship;
    return ship;
}

Entity* ShooterLevel::spawnPlayerBullet(glm::vec2 position, glm::vec2 velocity, float damage) {
    auto* bullet = createEntity();
    bullet->transform->setPosition(position);
    addSprite(bullet, Tex::PlayerBullet, {pxToMeters(16), pxToMeters(32)});
    addBodyWithBox(bullet, RigidBody2D::BodyType::Dynamic, {0.4f, 0.9f}, Layer::PlayerProjectile, Layer::Enemy,
            velocity, true, true);
    bullet->addComponent<Projectile>(damage, true);
    return bullet;
}

Entity* ShooterLevel::spawnEnemyBullet(glm::vec2 position, glm::vec2 velocity) {
    auto* bullet = createEntity();
    bullet->transform->setPosition(position);
    addSprite(bullet, Tex::EnemyBullet, {pxToMeters(16) * 1.3f, pxToMeters(16) * 1.3f}, getAnim(Tex::EnemyBullet, 8, 1, 14.0f));
    addBodyWithBox(bullet, RigidBody2D::BodyType::Dynamic, {0.4f, 0.4f}, Layer::EnemyProjectile, Layer::Player,
            velocity, true);
    bullet->addComponent<Projectile>(Tuning::EnemyBulletDamage, false);
    return bullet;
}

Entity* ShooterLevel::spawnEnemy(EnemyKind kind, glm::vec2 position, float direction) {
    auto* enemy = createEntity();
    enemy->transform->setPosition(position);

    glm::vec2 halfSize{1.0f};
    float hitHalfScale = 0.7f;
    float hp = 1.0f;

    switch (kind) {
        case EnemyKind::Rusher:
            halfSize = {pxToMeters(64), pxToMeters(32)};
            hp = Tuning::RusherHP;
            addSprite(enemy, Tex::Rusher, halfSize, getAnim(Tex::Rusher, 4, 6, 16.0f))->setFlipY(direction > 0.0f);
            break;
        case EnemyKind::Loner: {
            halfSize = {pxToMeters(64), pxToMeters(64)};
            hp = Tuning::LonerHP;
            addSprite(enemy, Tex::Loner, halfSize, getAnim(Tex::Loner, 4, 4, 10.0f))->setFlipX(direction < 0.0f);
            hitHalfScale = 0.6f;
            break;
        }
    }

    auto* health = enemy->addComponent<Health>(hp);
    addBodyWithBox(enemy, RigidBody2D::BodyType::Dynamic, halfSize * (hitHalfScale * 0.5f), Layer::Enemy,
        Layer::Player | Layer::PlayerProjectile);
    enemy->addComponent<Enemy>(kind, direction);

    health->OnDeath.bind([this, enemy, kind] {
        onEnemyKilled(enemy, kind);
    });
    return enemy;
}


void ShooterLevel::spawnExplosion(glm::vec2 position) {
    constexpr float pixels = 64.0f;
    const float fps = 24.0f;
    const auto animation = getAnim(Tex::Explode, 5, 2, fps, false);
    if (!m_explosion || !m_explosion->isAlive()) {
        m_explosion = createEntity();
        addSprite(m_explosion, Tex::Explode, {pxToMeters(pixels), pxToMeters(pixels)}, animation);
        m_explosion->getComponent<Animator>()->pause();
    }

    m_explosion->transform->setPosition(position);
    m_explosion->transform->setScale({pxToMeters(pixels), pxToMeters(pixels)});
    m_explosion->getComponent<Animator>()->play(animation, true);
}

void ShooterLevel::onPlayerDied() {
    if (!m_player) return;
    const glm::vec2 pos = m_player->transform->getPosition();
    m_player->destroy();

    spawnExplosion(pos);

    --m_lives;
    if (m_lives > 0) {
        m_phase = Phase::Respawning;
        m_phaseTimer = Tuning::RespawnDelay;
    } else {
        m_phase = Phase::GameOver;
        m_phaseTimer = Tuning::GameOverDelay;
        std::cout << "Xenon: GAME OVER, final score " << m_score << "\n";
    }
}

void ShooterLevel::onEnemyKilled(Entity* enemy, EnemyKind kind) {
    const glm::vec2 pos = enemy->transform->getPosition();
    enemy->destroy();

    int points = 0;
    switch (kind) {
        case EnemyKind::Rusher: points = Tuning::RusherScore; break;
        case EnemyKind::Loner:  points = Tuning::LonerScore; break;
    }
    addScore(points);

    spawnExplosion(pos);
}

// Waves / game flow
void ShooterLevel::gameDirector(float deltaTime) {
    switch (m_phase) {
        case Phase::Playing:
        case Phase::Respawning:
            if (m_phase == Phase::Respawning) {
                m_phaseTimer -= deltaTime;
                if (m_phaseTimer <= 0.0f) {
                    spawnPlayer(true);
                    m_phase = Phase::Playing;
                }
            }
            m_spawnTimer -= deltaTime;
            if (m_spawnTimer <= 0.0f) runNextPattern();
            break;

        case Phase::GameOver:
            m_phaseTimer -= deltaTime;
            if (m_phaseTimer <= 0.0f) restart();
            break;
    }
}

void ShooterLevel::runNextPattern() {
    const auto& bounds = worldBounds();
    const float rusherHalfHeight = pxToMeters(32.0f);
    const float spawnY = bounds.halfH + rusherHalfHeight - 0.1f;
    const float rusherHalfWidth = pxToMeters(64.0f);

    // Randomly choose between the two enemy patterns.
    switch (std::uniform_int_distribution(0, 1)(Math::RandomGenerator)) {
        case 0: {
            // Rushers enter from either vertical edge.
            const int count = std::min(2 + (m_difficulty * 2) / 6, 5);
            for (int i = 0; i < count; ++i) {
                const float x = Math::RandomRange(-bounds.halfW + rusherHalfWidth,
                                                  bounds.halfW - rusherHalfWidth);
                const bool fromTop = std::uniform_int_distribution(0, 1)(Math::RandomGenerator) == 0;
                const float y = fromTop ? spawnY : -spawnY;
                const float direction = fromTop ? -1.0f : 1.0f;
                // Schedule delayed spawn so they arent synced
                schedule(0.5f * static_cast<float>(i), [x, y, direction](ShooterLevel& l) {
                    l.spawnEnemy(EnemyKind::Rusher, {x, y}, direction);
                });
            }
            break;
        }
        case 1: {
            // Loners cross horizontally from a randomly chosen side.
            const float y = Math::RandomRange(-bounds.halfH * 0.3f, bounds.halfH * 0.5f);
            const float direction = std::uniform_int_distribution(0, 1)(Math::RandomGenerator) == 0 ? 1.0f : -1.0f;
            const float lonerHalfWidth = pxToMeters(64.0f);
            const float x = direction > 0.0f ? -bounds.halfW - lonerHalfWidth + 0.1f
                                             : bounds.halfW + lonerHalfWidth - 0.1f;
            spawnEnemy(EnemyKind::Loner, {x, y}, direction);
            // Spawn second loner out of sync once at half difficulty
            if (m_difficulty > (float)Tuning::MaxDifficulty * 0.5f) {
                schedule(0.5f, [this, x, y, direction](ShooterLevel& l) {
                    l.spawnEnemy(EnemyKind::Loner, {x, y}, -direction);
                });
            }
                break;
        }
        default:
        break;
    }

    m_difficulty = std::clamp(m_difficulty + 1, Tuning::MinDifficulty, Tuning::MaxDifficulty);
    m_spawnTimer = std::clamp(Tuning::MaxSpawnTimer - 0.15f * static_cast<float>(m_difficulty),
                              Tuning::MinSpawnTimer, Tuning::MaxSpawnTimer);
}

void ShooterLevel::restart() {
    for (const auto& ent : getEntities()) {
        if (ent->hasComponent<Enemy>() || ent->hasComponent<Projectile>() ||
            ent->hasComponent<Lifetime>() || ent->hasComponent<ShooterCharacter>()) {
            ent->destroy();
        }
    }
    m_scheduled.clear();

    m_score = 0;
    m_lives = Tuning::StartingLives;
    m_difficulty = Tuning::MinDifficulty;
    m_spawnTimer = Tuning::MaxSpawnTimer;
    m_phase = Phase::Playing;
    spawnPlayer(true);
}

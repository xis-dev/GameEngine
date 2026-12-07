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

    auto winSize = Engine::GetWindow()->getSize();
    auto& bounds = worldBounds();
    // The camera shows windowPixels / PixelsPerMeter units in total, so the visible half extent is half of that
    bounds.halfW = PhysicsWorld2D::Units::toMeters(static_cast<float>(winSize.first)) * 0.5f;
    bounds.halfH = PhysicsWorld2D::Units::toMeters(static_cast<float>(winSize.second)) * 0.5f;

    background = createEntity("background");
    // The quad is 1x1 units, so scale is the full size
    background->transform->setScale({bounds.halfW * 2.0f, bounds.halfH * 2.0f});
    auto* sR = background->addComponent<SpriteRenderer>(Engine::GetTextureManager()->getHandle(Tex::Background));
    sR->setZLayer(15);
    background->addComponent<ScrollingBackground>(Tuning::BackgroundScroll);


    auto* rock = createEntity("rock");
    rock->transform->setPosition({0.0f, 0.0f});

    rock->addComponent<ParallaxRock>(2.0f, worldBounds().halfH);

    auto* sprite = rock->addComponent<SpriteRenderer>(Engine::GetTextureManager()->getHandle("rockSheet"));


    m_score = 0;
    m_lives = Tuning::StartingLives;
    spawnPlayer(false);

    std::cout << "Xenon: WASD / arrows to move, hold SPACE to shoot.\n";
}

void ShooterLevel::onUpdate(float deltaTime) {
    Level::onUpdate(deltaTime);
}

void ShooterLevel::fixedUpdate(float deltaTime) {
    // Physics step, contact callbacks, then every entity's fixedUpdate
    Level::fixedUpdate(deltaTime);

    // Nothing is iterating the entity list from here on, so spawning is safe
    gameDirector(deltaTime);
    flushSchedule(deltaTime);
    updateHud();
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


// ============================================================================
// Factories
// ============================================================================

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
    addBody(bullet, RigidBody2D::BodyType::Dynamic, {0.4f, 0.9f}, Layer::PlayerProjectile, Layer::Enemy,
            velocity, true, true);
    bullet->addComponent<Projectile>(damage, true);
    return bullet;
}

Entity* ShooterLevel::spawnEnemyBullet(glm::vec2 position, glm::vec2 velocity) {
    auto* bullet = createEntity();
    bullet->transform->setPosition(position);
    addSprite(bullet, Tex::EnemyBullet, {pxToMeters(16) * 1.3f, pxToMeters(16) * 1.3f}, getAnim(Tex::EnemyBullet, 8, 1, 14.0f));
    addBody(bullet, RigidBody2D::BodyType::Dynamic, {0.4f, 0.4f}, Layer::EnemyProjectile, Layer::Player,
            velocity, true);
    bullet->addComponent<Projectile>(Tuning::EnemyBulletDamage, false);
    return bullet;
}

Entity* ShooterLevel::spawnEnemy(EnemyKind kind, glm::vec2 position, float phase) {
    auto* enemy = createEntity();
    enemy->transform->setPosition(position);

    glm::vec2 halfSize{1.0f};
    float hitHalfScale = 0.7f;
    float hp = 1.0f;

    switch (kind) {
        case EnemyKind::Rusher:
            halfSize = {pxToMeters(64), pxToMeters(32)};
            hp = Tuning::RusherHP;
            addSprite(enemy, Tex::Rusher, halfSize, getAnim(Tex::Rusher, 4, 6, 16.0f));
            break;
        case EnemyKind::Loner: {
            halfSize = {pxToMeters(64), pxToMeters(64)};
            hp = Tuning::LonerHP;
            addSprite(enemy, Tex::Loner, halfSize, getAnim(Tex::Loner, 4, 4, 10.0f));
            hitHalfScale = 0.6f;
            break;
        }
    }

    auto* health = enemy->addComponent<Health>(hp);
    addBody(enemy, RigidBody2D::BodyType::Dynamic, halfSize * (hitHalfScale * 0.5f), Layer::Enemy,
        Layer::Player | Layer::PlayerProjectile);
    enemy->addComponent<Enemy>(kind, phase);

    health->OnDeath.bind([this, enemy, kind] {
        onEnemyKilled(enemy, kind);
    });
    return enemy;
}


Entity* ShooterLevel::spawnExplosion(glm::vec2 position, ExplosionSize size) {
    auto* explosion = createEntity();
    explosion->transform->setPosition(position);

    const char* tex = Tex::Explode32;
    float pixels = 32.0f;
    switch (size) {
        case ExplosionSize::Small:  tex = Tex::Explode16; pixels = 16.0f; break;
        case ExplosionSize::Medium: tex = Tex::Explode32; pixels = 32.0f; break;
        case ExplosionSize::Large:  tex = Tex::Explode64; pixels = 64.0f; break;
    }
    const float fps = 24.0f;
    addSprite(explosion, tex, {pxToMeters(pixels), pxToMeters(pixels)}, getAnim(tex, 5, 2, fps, false));
    explosion->addComponent<Lifetime>(10.0f / fps);
    return explosion;
}

void ShooterLevel::onPlayerDied() {
    if (!m_player) return;
    const glm::vec2 pos = m_player->transform->getPosition();
    m_player->destroy();

    spawnExplosion(pos, ExplosionSize::Large);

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

    int points = Tuning::DroneScore;
    ExplosionSize size = ExplosionSize::Medium;
    float dropChance = 0.08f;
    switch (kind) {
        case EnemyKind::Rusher: points = Tuning::RusherScore; size = ExplosionSize::Medium; dropChance = 0.12f; break;
        case EnemyKind::Loner:  points = Tuning::LonerScore;  size = ExplosionSize::Large;  dropChance = 0.55f; break;
    }
    addScore(points);

    spawnExplosion(pos, size);
}


float ShooterLevel::randomRange(float a, float b) {
    return std::uniform_real_distribution<float>(a, b)(m_rng);
}

bool ShooterLevel::chance(float probability) {
    return randomRange(0.0f, 1.0f) < probability;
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
    const float spawnY = bounds.halfH + 4.0f;
    const float edge = bounds.halfW - (bounds.halfW / 2);

    // Randomly choose between the two enemies
    switch (std::uniform_int_distribution<int>(0, 1)(m_rng)) {
        case 0: {
            // Rushers dive at random columns
            const int count = std::min(2 + (m_difficulty * 2) / 6, 5);
            for (int i = 0; i < count; ++i) {
                const float x = randomRange(-edge * 2.0f, edge * 2.0f);
                schedule(0.5f * static_cast<float>(i), [x, spawnY](ShooterLevel& l) {
                    l.spawnEnemy(EnemyKind::Rusher, {x, spawnY});
                });
            }
            break;
        }
        case 1: {   // Loners, a pair once it gets harder
            const float x = randomRange(-edge + 6.0f, edge - 6.0f);
            spawnEnemy(EnemyKind::Loner, {x, spawnY});
            if (m_difficulty > 8) spawnEnemy(EnemyKind::Loner, {-x, spawnY}, 1.0f);
            break;
        }
        default:
        break;
    }

    ++m_difficulty;
    m_spawnTimer = std::max(1.8f, 4.5f - 0.15f * static_cast<float>(m_difficulty));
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
    m_difficulty = 0;
    m_patternIndex = 0;
    m_spawnTimer = 2.0f;
    m_phase = Phase::Playing;
    spawnPlayer(true);
}

void ShooterLevel::updateHud() {
}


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
#include "include/XenonCommon.h"

using namespace AGPEngine;
using namespace Xenon;

ShooterLevel* ShooterLevel::s_instance = nullptr;

ShooterLevel::ShooterLevel() {
    // Top down shooter: nothing falls. (Default Box2D gravity is (0, -10).)
    m_physicsWorldDescriptor.gravity = {0.0f, 0.0f};
    m_lives = Tuning::StartingLives;
}

ShooterLevel::~ShooterLevel() {
    if (s_instance == this) s_instance = nullptr;
}

// ============================================================================
// Setup
// ============================================================================

void ShooterLevel::onGameBegin() {
    Level::onGameBegin();
    s_instance = this;

    auto winSize = Engine::GetWindow()->getSize();
    auto& bounds = worldBounds();
    // The camera shows windowPixels / PixelsPerMeter units in total, so the visible half extent is half of that
    bounds.halfW = PhysicsWorld2D::Units::toMeters(static_cast<float>(winSize.first)) * 0.5f;
    bounds.halfH = PhysicsWorld2D::Units::toMeters(static_cast<float>(winSize.second)) * 0.5f;

    background = createEntity("background");
    // The quad is 1x1 units, so scale is the full size
    background->transform->setScale({bounds.halfW * 2.0f, bounds.halfH * 2.0f});
    auto* sR = background->addComponent<SpriteRenderer>(Engine::GetTextureManager()->getHandle(Tex::Background));
    sR->setZLayer(1);
    background->addComponent<ScrollingBackground>(Tuning::BackgroundScroll);

    // HUD. Created before any gameplay entity, so it is drawn first (see "draw order" note in the README).
    const float top = bounds.halfH - 1.5f;
    m_scoreText.init(*this, {-bounds.halfW + 1.0f, top}, 12, 0.5f);
    m_healthText.init(*this, {-bounds.halfW + 1.0f, top - 2.0f}, 13, 0.5f);
    m_livesText.init(*this, {bounds.halfW - 8.5f, top}, 8, 0.5f);
    m_weaponText.init(*this, {bounds.halfW - 8.5f, top - 2.0f}, 8, 0.5f);
    m_messageText.init(*this, {-9.0f * 2.0f, 4.0f}, 18, 1.0f);


    m_score = 0;
    m_lives = Tuning::StartingLives;
    spawnPlayer(false);

    std::cout << "Xenon: WASD / arrows to move, hold SPACE (or J / Left Ctrl) to shoot.\n";
}

// ============================================================================
// Per frame
// ============================================================================

void ShooterLevel::onUpdate(float deltaTime) {
    Level::onUpdate(deltaTime);
}

void ShooterLevel::fixedUpdate(float deltaTime) {
    // Physics step, contact callbacks, then every entity's fixedUpdate
    Level::fixedUpdate(deltaTime);

    // Nothing is iterating the entity list from here on, so spawning is safe
    director(deltaTime);
    flushQueue(deltaTime);
    updateHud();
}

void ShooterLevel::queue(std::function<void(ShooterLevel&)> action) {
    m_queue.push_back(std::move(action));
}

void ShooterLevel::schedule(float delaySeconds, std::function<void(ShooterLevel&)> action) {
    m_scheduled.push_back({delaySeconds, std::move(action)});
}

void ShooterLevel::flushQueue(float deltaTime) {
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

void ShooterLevel::kill(Entity* entity) {
    if (!entity || !entity->isAlive()) return;
    if (entity == m_player) m_player = nullptr;
    // The body stays in the Box2D world until the entity is erased at the end of the frame, so take it out of the
    // simulation right away or it could still hit things in the remaining fixed steps of this frame.
    if (auto* body = entity->getComponent<RigidBody2D>()) body->disable();
    destroyEntity(entity);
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
    addSprite(bullet, Tex::PlayerBullet, {px(16), px(32)});
    addBody(bullet, RigidBody2D::BodyType::Dynamic, {0.4f, 0.9f}, Layer::PlayerProjectile, Layer::Enemy,
            velocity, true, true);
    bullet->addComponent<Projectile>(damage, true);
    return bullet;
}

Entity* ShooterLevel::spawnEnemyBullet(glm::vec2 position, glm::vec2 velocity) {
    auto* bullet = createEntity();
    bullet->transform->setPosition(position);
    addSprite(bullet, Tex::EnemyBullet, {px(16) * 1.3f, px(16) * 1.3f}, getAnim(Tex::EnemyBullet, 8, 1, 14.0f));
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
        case EnemyKind::Drone:
            halfSize = {px(32), px(32)};
            hp = Tuning::DroneHP;
            addSprite(enemy, Tex::Drone, halfSize, getAnim(Tex::Drone, 8, 2, 14.0f));
            break;
        case EnemyKind::Rusher:
            halfSize = {px(64), px(32)};
            hp = Tuning::RusherHP;
            addSprite(enemy, Tex::Rusher, halfSize, getAnim(Tex::Rusher, 4, 6, 16.0f));
            break;
        case EnemyKind::Loner: {
            halfSize = {px(64), px(64)};
            hp = Tuning::LonerHP;
            const char* textures[] = {Tex::LonerA, Tex::LonerB, Tex::LonerC};
            const char* tex = textures[std::uniform_int_distribution<int>(0, 2)(m_rng)];
            addSprite(enemy, tex, halfSize, getAnim(tex, 4, 4, 10.0f));
            hitHalfScale = 0.6f;
            break;
        }
    }

    auto* health = enemy->addComponent<Health>(hp);
    addBody(enemy, RigidBody2D::BodyType::Dynamic, halfSize * (hitHalfScale * 0.5f), Layer::Enemy,
        Layer::Player | Layer::PlayerProjectile);
    enemy->addComponent<Enemy>(kind, phase);

    health->onDeath = [this, enemy, kind] { onEnemyKilled(enemy, kind); };
    return enemy;
}

Entity* ShooterLevel::spawnPickup(PickupType type, glm::vec2 position) {
    auto* pickup = createEntity();
    pickup->transform->setPosition(position);

    const char* tex = Tex::PUScore;
    switch (type) {
        case PickupType::Weapon: tex = Tex::PUWeapon; break;
        case PickupType::Shield: tex = Tex::PUShield; break;
        case PickupType::Speed:  tex = Tex::PUSpeed;  break;
        case PickupType::Life:   tex = Tex::PULife;   break;
        case PickupType::Score:  tex = Tex::PUScore;  break;
        case PickupType::Invuln: tex = Tex::PUInvuln; break;
    }
    // Everything is a 4x2 spinning orb except the (single image) life icon
    addSprite(pickup, tex, {px(32), px(32)},
              type == PickupType::Life ? nullptr : getAnim(tex, 4, 2, 8.0f));

    addBody(pickup, RigidBody2D::BodyType::Dynamic, {0.8f, 0.8f}, Layer::Default, Layer::Player,
            {0.0f, -Tuning::PickupFallSpeed});
    pickup->addComponent<Pickup>(type);
    return pickup;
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
    constexpr float fps = 24.0f;
    // 5x2 sheets, 10 frames, play once
    addSprite(explosion, tex, {px(pixels), px(pixels)}, getAnim(tex, 5, 2, fps, false));
    explosion->addComponent<Lifetime>(10.0f / fps);
    return explosion;
}

// ============================================================================
// Game events
// ============================================================================

void ShooterLevel::onPlayerDied() {
    if (!m_player) return;
    const glm::vec2 pos = m_player->transform->getPosition();
    kill(m_player);   // also clears m_player

    queue([pos](ShooterLevel& l) { l.spawnExplosion(pos, ExplosionSize::Large); });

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
    kill(enemy);

    int points = Tuning::DroneScore;
    ExplosionSize size = ExplosionSize::Medium;
    float dropChance = 0.08f;
    switch (kind) {
        case EnemyKind::Drone:  points = Tuning::DroneScore;  size = ExplosionSize::Medium; dropChance = 0.08f; break;
        case EnemyKind::Rusher: points = Tuning::RusherScore; size = ExplosionSize::Medium; dropChance = 0.12f; break;
        case EnemyKind::Loner:  points = Tuning::LonerScore;  size = ExplosionSize::Large;  dropChance = 0.55f; break;
    }
    addScore(points);

    // Roll the dice now, spawn later (we are inside a collision callback)
    const bool drop = chance(dropChance);
    const PickupType type = randomPickupType();
    queue([pos, size, drop, type](ShooterLevel& l) {
        l.spawnExplosion(pos, size);
        if (drop) l.spawnPickup(type, pos);
    });
}

void ShooterLevel::collectPickup(PickupType type, ShooterCharacter& ship) {
    switch (type) {
        case PickupType::Weapon: ship.upgradeWeapon(); addScore(100); break;
        case PickupType::Speed:  ship.addSpeed(); addScore(100); break;
        case PickupType::Shield:
            if (ship.health()) ship.health()->heal(Tuning::ShieldHeal);
            addScore(100);
            break;
        case PickupType::Invuln:
            if (ship.health()) ship.health()->setInvulnerable(Tuning::InvulnPickupTime);
            addScore(100);
            break;
        case PickupType::Life: ++m_lives; addScore(250); break;
        case PickupType::Score: addScore(Tuning::ScorePickupValue); break;
    }
}

PickupType ShooterLevel::randomPickupType() {
    // Weapon 6, Shield 6, Score 4, Speed 2, Invuln 2, Life 1
    static constexpr PickupType table[] = {
        PickupType::Weapon, PickupType::Weapon, PickupType::Weapon, PickupType::Weapon, PickupType::Weapon, PickupType::Weapon,
        PickupType::Shield, PickupType::Shield, PickupType::Shield, PickupType::Shield, PickupType::Shield, PickupType::Shield,
        PickupType::Score, PickupType::Score, PickupType::Score, PickupType::Score,
        PickupType::Speed, PickupType::Speed,
        PickupType::Invuln, PickupType::Invuln,
        PickupType::Life,
    };
    return table[std::uniform_int_distribution<size_t>(0, std::size(table) - 1)(m_rng)];
}

float ShooterLevel::randomRange(float a, float b) {
    return std::uniform_real_distribution<float>(a, b)(m_rng);
}

bool ShooterLevel::chance(float probability) {
    return randomRange(0.0f, 1.0f) < probability;
}

// ============================================================================
// Waves / game flow
// ============================================================================

void ShooterLevel::director(float deltaTime) {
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
    const float edge = bounds.halfW - 8.0f;

    switch (m_patternIndex++ % 4) {
        case 0: {   // A snake of drones, all following the same path
            const int count = 5 + std::min(m_difficulty / 4, 4);
            const float x0 = randomRange(-6.0f, 6.0f);
            for (int i = 0; i < count; ++i) {
                schedule(0.4f * static_cast<float>(i), [x0, spawnY](ShooterLevel& l) {
                    l.spawnEnemy(EnemyKind::Drone, {x0, spawnY}, 0.0f);
                });
            }
            break;
        }
        case 1: {   // Rushers dive at random columns
            const int count = std::min(2 + m_difficulty / 6, 5);
            for (int i = 0; i < count; ++i) {
                const float x = randomRange(-edge, edge);
                schedule(0.5f * static_cast<float>(i), [x, spawnY](ShooterLevel& l) {
                    l.spawnEnemy(EnemyKind::Rusher, {x, spawnY});
                });
            }
            break;
        }
        case 2: {   // Loners, a pair once it gets harder
            const float x = randomRange(-edge + 6.0f, edge - 6.0f);
            spawnEnemy(EnemyKind::Loner, {x, spawnY});
            if (m_difficulty > 8) spawnEnemy(EnemyKind::Loner, {-x, spawnY}, 1.0f);
            break;
        }
        default:
            // Disabled droneesd
        break;
        {  // Two drone snakes crossing paths
            const int count = 4 + std::min(m_difficulty / 5, 3);
            const float pi = std::numbers::pi_v<float>;
            for (int i = 0; i < count; ++i) {
                schedule(0.45f * static_cast<float>(i), [spawnY, pi](ShooterLevel& l) {
                    l.spawnEnemy(EnemyKind::Drone, {-14.0f, spawnY}, 0.0f);
                    l.spawnEnemy(EnemyKind::Drone, {14.0f, spawnY}, pi);
                });
            }
            break;
        }
    }

    ++m_difficulty;
    m_spawnTimer = std::max(1.8f, 4.5f - 0.15f * static_cast<float>(m_difficulty));
}

void ShooterLevel::restart() {
    for (const auto& ent : getEntities()) {
        if (ent->hasComponent<Enemy>() || ent->hasComponent<Projectile>() || ent->hasComponent<Pickup>() ||
            ent->hasComponent<Lifetime>() || ent->hasComponent<ShooterCharacter>()) {
            kill(ent.get());
        }
    }
    m_queue.clear();
    m_scheduled.clear();

    m_score = 0;
    m_lives = Tuning::StartingLives;
    m_difficulty = 0;
    m_patternIndex = 0;
    m_spawnTimer = 2.0f;
    m_phase = Phase::Playing;
    spawnPlayer(true);
}

// ============================================================================
// HUD
// ============================================================================

void ShooterLevel::updateHud() {
  /*  m_scoreText.set(std::format("SCORE {:06}", m_score));
    m_livesText.set(std::format("LIVES {}", std::max(m_lives, 0)));

    std::string healthLine = "HP ";
    std::string weaponLine = "WEAPON ";*/
    if (m_player) {
        if (auto* health = m_player->getComponent<Health>()) {
            const int bars = static_cast<int>(std::ceil(health->fraction() * 10.0f));
            //healthLine += std::string(static_cast<size_t>(std::clamp(bars, 0, 10)), '#');
        }
        if (auto* ship = m_player->getComponent<ShooterCharacter>()) {
            //weaponLine += std::to_string(ship->weaponLevel());
        }
    }
  //  m_healthText.set(healthLine);
   // m_weaponText.set(weaponLine);

   // m_messageText.set(m_phase == Phase::GameOver ? "    GAME  OVER" : "");
}
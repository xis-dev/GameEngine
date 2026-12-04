#pragma once

#include <functional>
#include <random>
#include <vector>

#include "glm/vec2.hpp"

#include "AGP_Engine/Core/Level.h"

#include "BitmapText.h"
#include "Enemy.h"
#include "Pickup.h"

class ShooterCharacter;

// The game itself: owns score / lives, spawns the waves and hands out the factory functions for every game object.
//
// Threading rule of thumb for this engine: Level::update / fixedUpdate loop over the entity list, so components must
// NOT create entities while they run (push_back during iteration is undefined behaviour). Use queue() from components,
// the queued actions run at the end of ShooterLevel::fixedUpdate, when nothing is iterating. Destroying is safe
// anywhere, kill() only flags the entity and the engine removes it at the end of the frame.
class ShooterLevel: public AGPEngine::Level{

public:
    ShooterLevel();
    ~ShooterLevel() override;

    static ShooterLevel* Get() { return s_instance; }

    void onGameBegin() override;
    void onUpdate(float deltaTime) override;
    void fixedUpdate(float deltaTime) override;

    // ---- deferred actions -------------------------------------------------
    void queue(std::function<void(ShooterLevel&)> action);
    void schedule(float delaySeconds, std::function<void(ShooterLevel&)> action);
    // Disable physics and flag for removal. Safe to call from collision callbacks and component updates.
    void kill(AGPEngine::Entity* entity);

    // ---- factories (only call outside of component updates, or through queue()) ----
    AGPEngine::Entity* spawnPlayer(bool invulnerable);
    AGPEngine::Entity* spawnPlayerBullet(glm::vec2 position, glm::vec2 velocity, float damage);
    AGPEngine::Entity* spawnEnemyBullet(glm::vec2 position, glm::vec2 velocity);
    AGPEngine::Entity* spawnEnemy(EnemyKind kind, glm::vec2 position, float phase = 0.0f);
    AGPEngine::Entity* spawnPickup(PickupType type, glm::vec2 position);
    enum class ExplosionSize { Small, Medium, Large };
    AGPEngine::Entity* spawnExplosion(glm::vec2 position, ExplosionSize size);

    // ---- game events -------------------------------------------------------
    void onPlayerDied();
    void onEnemyKilled(AGPEngine::Entity* enemy, EnemyKind kind);
    void collectPickup(PickupType type, ShooterCharacter& ship);
    void addScore(int points) { m_score += points; }

    [[nodiscard]] AGPEngine::Entity* player() const { return m_player; }
    [[nodiscard]] int score() const { return m_score; }
    [[nodiscard]] int lives() const { return m_lives; }

    AGPEngine::Entity* background{};

private:
    enum class Phase { Playing, Respawning, GameOver };

    struct Scheduled {
        float timeLeft;
        std::function<void(ShooterLevel&)> action;
    };

    void director(float deltaTime);
    void runNextPattern();
    void flushQueue(float deltaTime);
    void restart();
    void updateHud();
    float randomRange(float a, float b);
    bool chance(float probability);
    PickupType randomPickupType();

    static ShooterLevel* s_instance;

    std::vector<std::function<void(ShooterLevel&)>> m_queue{};
    std::vector<Scheduled> m_scheduled{};

    AGPEngine::Entity* m_player{nullptr};
    Phase m_phase{Phase::Playing};
    float m_phaseTimer{0.0f};
    float m_spawnTimer{2.0f};
    int m_patternIndex{0};
    int m_difficulty{0};

    int m_score{0};
    int m_lives{3};

    BitmapText m_scoreText{};
    BitmapText m_healthText{};
    BitmapText m_livesText{};
    BitmapText m_weaponText{};
    BitmapText m_messageText{};

    std::mt19937 m_rng{std::random_device{}()};
};
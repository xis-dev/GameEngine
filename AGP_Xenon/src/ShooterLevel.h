#pragma once

#include <functional>
#include <random>
#include <vector>

#include "glm/vec2.hpp"

#include "AGP_Engine/Core/Level.h"

#include "Enemy.h"

class ShooterCharacter;

// The game itself: owns score / lives, spawns the waves and hands out the factory functions for every game object.
class ShooterLevel: public AGPEngine::Level{

public:
    ShooterLevel();
    ~ShooterLevel() override;

    static ShooterLevel* Get() { return Instance; }

    void onGameBegin() override;
    void onUpdate(float deltaTime) override;
    void fixedUpdate(float deltaTime) override;

    void schedule(float delaySeconds, std::function<void(ShooterLevel&)> action);

    // Spawn funcs
    AGPEngine::Entity* spawnPlayer(bool invulnerable);
    AGPEngine::Entity* spawnPlayerBullet(glm::vec2 position, glm::vec2 velocity, float damage);
    AGPEngine::Entity* spawnEnemyBullet(glm::vec2 position, glm::vec2 velocity);
    AGPEngine::Entity* spawnEnemy(EnemyKind kind, glm::vec2 position, float direction);
    void spawnExplosion(glm::vec2 position);

    // Game events
    void onPlayerDied();
    void onEnemyKilled(AGPEngine::Entity* enemy, EnemyKind kind);
    void addScore(const int points) { m_score += points; }

    [[nodiscard]] AGPEngine::Entity* player() const {
        return m_player && m_player->isAlive() ? m_player : nullptr;
    }
    [[nodiscard]] int score() const { return m_score; }
    [[nodiscard]] int lives() const { return m_lives; }

    AGPEngine::Entity* background{};

private:
    enum class Phase { Playing, Respawning, GameOver };

    struct Scheduled {
        float timeLeft;
        std::function<void(ShooterLevel&)> action;
    };

    void gameDirector(float deltaTime);
    void runNextPattern();
    void flushSchedule(float deltaTime);
    void restart();

    static ShooterLevel* Instance;

    std::vector<std::function<void(ShooterLevel&)>> m_queue{};
    std::vector<Scheduled> m_scheduled{};

    AGPEngine::Entity* m_player{nullptr};
    AGPEngine::Entity* m_explosion{nullptr};
    Phase m_phase{Phase::Playing};
    float m_phaseTimer{0.0f};
    float m_spawnTimer{2.0f};
    int m_difficulty{0};

    int m_score{0};
    int m_lives{3};

};
#pragma once

#include <algorithm>
#include <cstdint>
#include <random>
#include <vector>

#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Resources/Texture2D.h"
#include "glm/vec2.hpp"
#include "Rusher.h"
#include "AGP_Engine/Core/Engine.h"

    template<typename T>
    requires std::derived_from<T, Enemy>
    class EnemySpawner : public AGPEngine::Component {

    public:
        struct Config {
            struct Anim {
                AGPEngine::ResourceHandle<AGPEngine::Texture2D> texture{};

                uint32_t spriteRows{1};
                uint32_t spriteCols{1};
                float fps{1.0f};
            } idleInfo, deathInfo;

            size_t poolSize{4};
            float minSpawnInterval{3.0f};
            float maxSpawnInterval{7.0f};
            float speed{7.0f};
            glm::vec2 sizeScale{2.0f};
            // Keep x axis as fixed when getting sprite aspect ratio
            bool spriteAspectWithX{true};
            uint32_t seed{0};
        };

        void init(AGPEngine::Level& level, const Config& config);
        void update(float deltaTime) override;

        [[nodiscard]] size_t getPoolSize() const { return m_pool.size(); }

    private:
        float randomInterval() {return std::uniform_real_distribution<float>(m_config.minSpawnInterval, m_config.maxSpawnInterval)(m_rng);}
        virtual void spawnOne();
        AGPEngine::ScopedBinding<int, int> m_winResizedBinding{};
        void onWinResized(int width, int height);

        Config m_config{};
        std::vector<T*> m_pool{};
        std::mt19937 m_rng{};
        glm::vec2 m_cameraCenter{};
        glm::vec2 m_worldSize{};
        float m_viewHalfWidth{};
        float m_viewHalfHeight{};
        float m_timeUntilSpawn{};
        bool m_initialized{};
    };

template<typename T> requires std::derived_from<T, Enemy>
void EnemySpawner<T>::init(AGPEngine::Level &level, const Config &config) {

        if (m_initialized) {
            std::cerr << "XENON::RUSHER_SPAWNER: Already initialized.\n";
            return;
        }

    m_config = config;

    auto* textureManager = AGPEngine::Engine::GetTextureManager();
    if (!textureManager) {
        std::cerr << "XENON::RUSHER_SPAWNER: Texture manager is unavailable.\n";
        return;
    }

    const auto makeAnimation = [textureManager](const Config::Anim& info, bool loop) {
        if (!info.texture || !textureManager->get(info.texture) ||
            info.spriteRows == 0 || info.spriteCols == 0 || info.fps <= 0.0f) {
            return std::shared_ptr<AGPEngine::Animation>{};
        }

        const auto sheet = AGPEngine::SpriteSheet::Create(
            info.texture, info.spriteCols, info.spriteRows);
        if (!sheet) return std::shared_ptr<AGPEngine::Animation>{};

        auto animation = std::make_shared<AGPEngine::Animation>();
        animation->sheet = sheet;
        animation->fps = info.fps;
        animation->loop = loop;
        for (uint32_t frame = 0; frame < sheet->frames.size(); ++frame) {
            animation->frames.push_back(frame);
        }
        return animation;
    };

    auto idleAnim = makeAnimation(config.idleInfo, true);
    if (!idleAnim) {
        std::cerr << "XENON::RUSHER_SPAWNER: Could not create the enemy idle animation.\n";
        return;
    }

    auto deathAnim = makeAnimation(config.deathInfo, false);
    if (!deathAnim) {
        std::cerr << "XENON::RUSHER_SPAWNER: Could not create the enemy death animation.\n";
        return;
    }

    const auto& idleSheet = idleAnim->sheet;

    auto* window = AGPEngine::Engine::GetWindow();
    if (!window) {
        std::cerr << "XENON::RUSHER_SPAWNER: Window is unavailable.\n";
        return;
    }

    m_winResizedBinding = window->OnResized.bindScoped(this, &EnemySpawner::onWinResized);

    const auto [width, height] = window->getSize();
    if (width <= 0 || height <= 0) {
        std::cerr << "XENON::RUSHER_SPAWNER: Window has invalid dimensions.\n";
        return;
    }

    const float aspect = static_cast<float>(width) / static_cast<float>(height);
    m_viewHalfHeight = AGPEngine::PhysicsWorld2D::Units::toMeters(static_cast<float>(height)) * 0.5f;
    m_viewHalfWidth = m_viewHalfHeight * aspect;
    m_cameraCenter = AGPEngine::Engine::Get()->getRenderer().getCamera().getPosition();
    m_rng.seed(m_config.seed != 0 ? m_config.seed : std::random_device{}());

    m_pool.reserve(m_config.poolSize);
    for (size_t i = 0; i < m_config.poolSize; ++i) {
        auto* entity = level.createEntity();
        if (!entity) continue;

        auto* sprite = entity->addComponent<AGPEngine::SpriteRenderer>();
        auto* animator = entity->addComponent<AGPEngine::Animator>(sprite);
        auto* enemy = entity->addComponent<T>();
        if (!sprite || !animator || !enemy) {
            level.destroyEntity(entity);
            continue;
        }

        const float frameAspect = config.spriteAspectWithX ? idleSheet->frameSizePx.y / idleSheet->frameSizePx.x : idleSheet->frameSizePx.x / idleSheet->frameSizePx.y;

        if (config.spriteAspectWithX) {

            m_worldSize = {
                config.sizeScale.x ,
                config.sizeScale.x * frameAspect};
        }
        else {
            m_worldSize = {
                config.sizeScale.y * frameAspect,
                config.sizeScale.y};
        }

        enemy->configure(idleAnim, deathAnim, m_worldSize,
                         {m_viewHalfWidth, m_viewHalfHeight});
        m_pool.push_back(enemy);
    }

    if (m_pool.empty()) {
        std::cerr << "XENON::RUSHER_SPAWNER: Failed to create any pooled Rusher entities.\n";
        return;
    }

    m_timeUntilSpawn = randomInterval();
    m_initialized = true;
}

template<typename T> requires std::derived_from<T, Enemy>
void EnemySpawner<T>::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_initialized) return;

    m_timeUntilSpawn -= deltaTime;
    if (m_timeUntilSpawn > 0.0f) return;

    const bool hasAvailableRusher = std::ranges::any_of(m_pool, [](const Rusher* rusher) {
        return rusher && !rusher->isActive();
    });
    if (!hasAvailableRusher) {
        m_timeUntilSpawn = 0.25f;
        return;
    }

    spawnOne();
    m_timeUntilSpawn = randomInterval();
}

template<typename T> requires std::derived_from<T, Enemy>
void EnemySpawner<T>::spawnOne() {
    for (T* enemy : m_pool) {
        if (!enemy || enemy->isActive()) continue;

        const bool fromTop = std::uniform_int_distribution<int>(0, 1)(m_rng) == 0;
        const float halfH = m_worldSize.y * 0.5f;
        const float halfW = m_worldSize.x * 0.5f;

        const float spawnY = m_cameraCenter.y + (fromTop ?  m_viewHalfHeight + halfH
                                                 : -m_viewHalfHeight - halfH);
        const float margin = std::min(m_viewHalfWidth, halfW);
        const float minX = m_cameraCenter.x - m_viewHalfWidth + margin;
        const float maxX = m_cameraCenter.x + m_viewHalfWidth - margin;
        const float spawnX = std::uniform_real_distribution<float>(minX, maxX)(m_rng);
        enemy->activate({spawnX, spawnY}, fromTop ? -m_config.speed : m_config.speed);
        return;
    }
}

// Specialization for Rusher
template<>
inline void EnemySpawner<Rusher>::spawnOne() {
    for (Rusher* rusher : m_pool) {
        if (!rusher || rusher->isActive()) continue;

        const bool fromTop = std::uniform_int_distribution<int>(0, 1)(m_rng) == 0;
        const float halfH = m_worldSize.y * 0.5f;
        const float halfW = m_worldSize.x * 0.5f;

        const float spawnY = m_cameraCenter.y + (fromTop ?  m_viewHalfHeight + halfH
                                                 : -m_viewHalfHeight - halfH);
        const float margin = std::min(m_viewHalfWidth, halfW);
        const float minX = m_cameraCenter.x - m_viewHalfWidth + margin;
        const float maxX = m_cameraCenter.x + m_viewHalfWidth - margin;
        const float spawnX = std::uniform_real_distribution<float>(minX, maxX)(m_rng);
        rusher->activate({spawnX, spawnY}, fromTop ? -m_config.speed : m_config.speed);
        return;
    }
}

// Specialization for Loner

template<typename T> requires std::derived_from<T, Enemy>
void EnemySpawner<T>::onWinResized(int width, int height) {
    // TODO: Destruction height & spawn height
    m_viewHalfWidth = AGPEngine::PhysicsWorld2D::Units::toMeters(width * 0.5f);
    m_viewHalfHeight = AGPEngine::PhysicsWorld2D::Units::toMeters(height * 0.5f);

    for (auto* enemy : m_pool) {
        enemy->setDespawnPos({m_viewHalfWidth, m_viewHalfHeight});
    }
}

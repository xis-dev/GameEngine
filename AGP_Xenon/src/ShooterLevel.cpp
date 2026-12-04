#include "../include/ShooterLevel.h"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Resources/Texture2D.h"
#include "include/ScrollingRockLayer.h"
#include "include/EnemySpawner.h"

#include <iostream>

#include "include/ShooterCharacter.h"

void ShooterLevel::onGameBegin() {
    auto* textureManager = AGPEngine::Engine::GetTextureManager();
    const auto blocks = textureManager->getHandle("blocks");

    auto* renderer = AGPEngine::Engine::GetRenderer();
    const auto background = textureManager->getHandle("background");
    m_backgroundEntity = createEntity();
    if (m_backgroundEntity) {
        auto* br = m_backgroundEntity->addComponent<AGPEngine::SpriteRenderer>(background);
        resizeBackground(renderer->getViewportWidth(), renderer->getViewportHeight());
        m_viewportResizedBinding = renderer->OnViewportResized.bindScoped(
            this, &ShooterLevel::resizeBackground);
        if (br) br->setZLayer(10);
    } else {
        std::cerr << "XENON::SHOOTER_LEVEL: Failed to create the background entity.\n";
    }

    const auto sheet = AGPEngine::SpriteSheet::Create(blocks, 8, 32);

    // if (sheet) {
    //     const auto addRockLayer = [this, &sheet](int count, float speed, uint32_t zLayer,
    //                                             const glm::vec4& tint, uint32_t seed) {
    //         auto* controller = createEntity();
    //         if (!controller) {
    //             std::cerr << "XENON::SHOOTER_LEVEL: Failed to create a parallax layer controller.\n";
    //             return;
    //         }
    //         auto* layer = controller->addComponent<Xenon::ScrollingRockLayer>();
    //         if (!layer) {
    //             std::cerr << "XENON::SHOOTER_LEVEL: Failed to add a parallax layer component.\n";
    //             return;
    //         }
    //         Xenon::ScrollingRockLayer::Config config{};
    //         config.texture = sheet->texture;
    //         config.regions = sheet->frames;
    //         config.count = count;
    //         config.speed = speed;
    //         config.zLayer = zLayer;
    //         config.tint = tint;
    //         config.seed = seed;
    //         layer->init(*this, config);
    //     };
    //
    //     addRockLayer(12, 0.45f, 0, {0.45f, 0.55f, 0.75f, 0.45f}, 1);
    //     addRockLayer(8, 1.2f, 1, {1.0f, 1.0f, 1.0f, 0.0f}, 2);
    // } else {
    //     std::cerr << "XENON::SHOOTER_LEVEL: Could not create the Blocks.bmp sprite sheet; parallax layers are disabled.\n";
    // }

    if (auto* rusherSpawnerEntity = createEntity()) {
        if (auto* spawner = rusherSpawnerEntity->addComponent<EnemySpawner<Rusher>>()) {
            EnemySpawner<Rusher>::Config config{};
            config.idleInfo.texture = textureManager->getHandle("rusher");
            config.idleInfo.spriteCols = 4;
            config.idleInfo.spriteRows = 6;
            config.idleInfo.fps = 1.0f;
            config.deathInfo.texture = textureManager->getHandle("rusherDeath");
            config.deathInfo.spriteCols = 5;
            config.deathInfo.spriteRows = 2;
            config.deathInfo.fps = 1.0f;
            config.poolSize = 4;
            config.minSpawnInterval = 2.5f;
            config.maxSpawnInterval = 6.0f;
            config.sizeScale = glm::vec2{2.5f};
            config.speed = 0.5f;
            config.seed = 2026;
            spawner->init(*this, config);
        }
    } else {
        std::cerr << "XENON::SHOOTER_LEVEL: Failed to create the Rusher spawner entity.\n";
    }

    auto* ship = createEntity("PlayerShip");
    ship->addComponent<ShooterCharacter>();
}

void ShooterLevel::resizeBackground(int, int) {
    if (!m_backgroundEntity) return;

    const auto& camera = AGPEngine::Engine::GetRenderer()->getCamera();
    const float worldHeight = camera.getViewHeight() / camera.getZoom();
    const float worldWidth = worldHeight * camera.getAspect();
    m_backgroundEntity->transform->setScale({
        worldWidth, worldHeight});
}

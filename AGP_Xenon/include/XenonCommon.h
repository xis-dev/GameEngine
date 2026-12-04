#pragma once

// Shared helpers + tuning values for the Xenon game code.
//
// World units cheat sheet (derived from how Camera2D / the quad mesh work today):
//   * the quad mesh is 1x1 units, so Transform scale == the full sprite size in world units
//   * the camera shows (windowPixels / 16) units in total => 16 pixels per world unit
//   * so px(N) below gives the Transform scale that shows an N pixel sprite 1:1. Colliders take HALF extents,
//     so a collider that covers that sprite exactly is px(N) / 2.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "glm/vec2.hpp"

#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Physics/BoxCollisionShape2D.h"
#include "AGP_Engine/Physics/CollisionLayer.h"
#include "AGP_Engine/Physics/PhysicsWorld2D.h"

namespace Xenon {

    // Scale that shows an N pixel sprite 1:1 (also the matching collider half extent)
    inline constexpr float px(float pixels) { return AGPEngine::PhysicsWorld2D::Units::toMeters(pixels); }

    // Visible area is x in [-halfW, halfW], y in [-halfH, halfH]. Filled in by ShooterLevel::onGameBegin.
    struct Bounds { float halfW{32.0f}; float halfH{32.0f}; };
    inline Bounds& worldBounds() { static Bounds b; return b; }

    // Names the textures are registered under in createGame() (main.cpp)
    namespace Tex {
        inline constexpr const char* Background   = "shooterBackground";
        inline constexpr const char* Ship         = "playerIdle";
        inline constexpr const char* PlayerBullet = "playerBullet";
        inline constexpr const char* EnemyBullet  = "enemyBullet";
        inline constexpr const char* Drone        = "drone";
        inline constexpr const char* Rusher       = "rusher";
        inline constexpr const char* LonerA       = "lonerA";
        inline constexpr const char* LonerB       = "lonerB";
        inline constexpr const char* LonerC       = "lonerC";
        inline constexpr const char* Explode16    = "explode16";
        inline constexpr const char* Explode32    = "explode32";
        inline constexpr const char* Explode64    = "explode64";
        inline constexpr const char* PUWeapon     = "puWeapon";
        inline constexpr const char* PUShield     = "puShield";
        inline constexpr const char* PUSpeed      = "puSpeed";
        inline constexpr const char* PUScore      = "puScore";
        inline constexpr const char* PUInvuln     = "puInvuln";
        inline constexpr const char* PULife       = "puLife";
        inline constexpr const char* Font         = "font8x8";
    }

    // Everything you will want to tweak while playtesting lives here.
    namespace Tuning {
        // Player
        inline constexpr float PlayerHP            = 100.0f;
        inline constexpr float PlayerSpeed         = 30.0f;   // world units / second
        inline constexpr float PlayerFireInterval  = 0.14f;   // seconds between volleys
        inline constexpr float PlayerBulletSpeed   = 62.0f;
        inline constexpr float PlayerBulletDamage  = 10.0f;
        inline constexpr int   PlayerMaxWeapon     = 4;
        inline constexpr int   StartingLives       = 3;
        inline constexpr float RespawnDelay        = 1.5f;
        inline constexpr float RespawnInvuln       = 2.5f;
        inline constexpr float InvulnPickupTime    = 6.0f;
        inline constexpr float GameOverDelay       = 4.0f;
        // Enemies
        inline constexpr float DroneHP             = 20.0f;
        inline constexpr float RusherHP            = 30.0f;
        inline constexpr float LonerHP             = 80.0f;
        inline constexpr float EnemyBulletSpeed    = 20.0f;
        inline constexpr float EnemyBulletDamage   = 10.0f;
        inline constexpr float RamDamageToPlayer   = 25.0f;
        inline constexpr float RamDamageToEnemy    = 40.0f;
        inline constexpr float RamInvuln           = 1.0f;    // i-frames after a collision with an enemy
        inline constexpr int   DroneScore          = 100;
        inline constexpr int   RusherScore         = 150;
        inline constexpr int   LonerScore          = 300;
        // Pickups
        inline constexpr float ShieldHeal          = 50.0f;
        inline constexpr int   ScorePickupValue    = 500;
        inline constexpr float PickupFallSpeed     = 6.0f;
        // Background
        inline constexpr float BackgroundScroll    = 0.06f;   // uv units / second
    }

    using Layer = AGPEngine::CollisionLayer;

    // Frame indices in visual reading order (left->right, top->bottom).
    // SpriteSheet frame 0 is the BOTTOM-left cell because the engine flips images on load, so a plain
    // 0..N-1 animation on a multi-row sheet plays its rows bottom-up.
    inline std::vector<uint32_t> readingOrder(int cols, int rows) {
        std::vector<uint32_t> out;
        out.reserve(static_cast<size_t>(cols) * rows);
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                out.push_back(static_cast<uint32_t>((rows - 1 - r) * cols + c));
        return out;
    }

    // Builds (and caches) an animation over a texture laid out as cols x rows equally sized cells.
    // Empty `frames` means every cell in reading order.
    inline std::shared_ptr<const AGPEngine::Animation> getAnim(const std::string& texture, int cols, int rows,
                                                               float fps, bool loop = true,
                                                               std::vector<uint32_t> frames = {}) {
        static std::unordered_map<std::string, std::shared_ptr<const AGPEngine::Animation>> cache;
        const std::string key = texture + "|" + std::to_string(cols) + "x" + std::to_string(rows) + "|" +
                                std::to_string(fps) + "|" + (loop ? "L" : "O") + "|" + std::to_string(frames.size());
        if (auto it = cache.find(key); it != cache.end()) return it->second;

        auto handle = AGPEngine::Engine::GetTextureManager()->getHandle(texture);
        auto sheet = AGPEngine::SpriteSheet::Create(handle, cols, rows);
        if (!sheet) return nullptr;
        if (frames.empty()) frames = readingOrder(cols, rows);

        auto anim = std::make_shared<const AGPEngine::Animation>(AGPEngine::Animation{
            .sheet = sheet, .frames = std::move(frames), .fps = fps, .loop = loop});
        cache[key] = anim;
        return anim;
    }

    // Sprite + optional animation. `halfSize` is the Transform scale, see px().
    inline AGPEngine::SpriteRenderer* addSprite(AGPEngine::Entity* e, const std::string& texture, glm::vec2 halfSize,
                                                const std::shared_ptr<const AGPEngine::Animation>& anim = nullptr) {
        e->transform->setScale(halfSize);
        auto handle = AGPEngine::Engine::GetTextureManager()->getHandle(texture);
        auto* sr = e->addComponent<AGPEngine::SpriteRenderer>(handle);
        if (anim) {
            auto* animator = e->addComponent<AGPEngine::Animator>(sr);
            animator->play(anim);
        }
        return sr;
    }

    // Rigid body + box collider with the flags the gameplay needs (top-down shooter => no gravity, no spin).
    // IMPORTANT: set the entity's Transform position BEFORE calling this, the body is created at that position.
    // Box2D never makes contacts between two kinematic bodies, so enemies/bullets/pickups are Dynamic and only
    // the player is Kinematic.
    inline AGPEngine::RigidBody2D* addBody(AGPEngine::Entity* e, AGPEngine::RigidBody2D::BodyType type,
                                       glm::vec2 halfExtents, Layer layer,
                                       AGPEngine::CollisionLayerMask collidesWith,
                                       glm::vec2 velocity = {0.0f, 0.0f}, bool bullet = false,
                                       bool sensor = false) {
        AGPEngine::RigidBody2D::Settings settings{};
        settings.type = type;
        settings.gravityScale = 0.0f;
        settings.linearVelocity = velocity;
        settings.isBullet = bullet;
        settings.enableSleep = false;
        settings.motionLocks.angularZ = true;

        auto* body = e->addComponent<AGPEngine::RigidBody2D>(settings);
        body->setCollisionShape<AGPEngine::BoxCollisionShape2D>(halfExtents.x, halfExtents.y);

        // Filtering + contact events live on RigidBody2D::CollisionSettings, not on the shape.
        AGPEngine::RigidBody2D::CollisionSettings cs{};
        cs.collisionFilter.layer        = layer;
        cs.collisionFilter.collidesWith = collidesWith;
        cs.isSensor                     = sensor;
        // Box2D requires sensor events enabled on both shapes in an overlap pair.
        cs.enableSensorEvents           = true;
        // Off by default, without this onContactBegin never fires
        cs.enableContactEvents          = true;
        body->changeCollisionSettings(cs);

        return body;
    }
}
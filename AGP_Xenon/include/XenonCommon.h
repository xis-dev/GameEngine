//
// Created by Joni on 04/12/2026.
//

#ifndef AGP_XENON_XENONCOMMON_H
#define AGP_XENON_XENONCOMMON_H

#endif //AGP_XENON_XENONCOMMON_H

#pragma once

// Shared helpers + tuning values for the Xenon game code.
//
// World units cheat sheet (derived from how Camera2D / the quad mesh work today):
//   * the quad mesh is 2x2 units, so Transform scale == HALF the sprite size in world units
//   * the camera shows (windowPixels / 16) units on each side of the origin => 8 pixels per world unit
//   * so px(N) below gives the Transform scale that shows an N pixel sprite 1:1, and it is also the
//     half-extent of a collider that exactly covers that sprite.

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
}


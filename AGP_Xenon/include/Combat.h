#pragma once

namespace AGPEngine {
    class Entity;
    class RigidBody2D;
}

namespace AGP_Xenon::Combat {

    // Single entry point for every collision in the game. Each gameplay component (Projectile, Enemy, Pickup,
    // ShooterCharacter) forwards its onContactBegin here and the rules live in one place:
    //   projectile  -> target : damage the target, remove the projectile
    //   enemy       -> player : ram damage to both
    //   pickup      -> player : apply the pickup
    //
    // It is written to be idempotent and tolerant: it ignores nullptr / self / dead entities, and the second
    // notification of the same pair (both sides get a callback) finds the first one already resolved.
    void dispatch(AGPEngine::Entity* self, AGPEngine::RigidBody2D* other);
}
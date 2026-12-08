//
// Created by Joni on 04/12/2026.
//

#include "Combat.h"

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"

#include "Enemy.h"
#include "Health.h"
#include "Projectile.h"
#include "ShooterCharacter.h"
#include "ShooterLevel.h"
#include "Common.h"

using namespace AGPEngine;

namespace AGP_Xenon::Combat {
    namespace {

        void projectileHit(Entity* projectileEnt, Entity* target) {
            auto* projectile = projectileEnt->getComponent<Projectile>();
            auto* health = target->getComponent<Health>();
            if (!projectile || !health) return;

            const bool validTarget = projectile->fromPlayer ? target->hasComponent<Enemy>()
                                                            : target->hasComponent<ShooterCharacter>();
            if (!validTarget) return;

            health->takeDamage(projectile->damage);
        }

        // Ram between an enemy and player
        void ram(Entity* enemyEnt, Entity* playerEnt) {
            auto* playerHealth = playerEnt->getComponent<Health>();
            auto* enemyHealth = enemyEnt->getComponent<Health>();
            if (!playerHealth || !enemyHealth) return;

            if (playerHealth->takeDamage(Tuning::RamDamageToPlayer)) {
                playerHealth->setInvulnerable(Tuning::RamInvuln);
                enemyHealth->takeDamage(Tuning::RamDamageToEnemy);
            }
        }

        void resolve(Entity* a, Entity* b) {
            if (a->hasComponent<Projectile>()) {
                projectileHit(a, b);
            }
            else if (a->hasComponent<Enemy>() && b->hasComponent<ShooterCharacter>()) {
                ram(a, b);
            }
        }
    }

    void dispatch(Entity* self, RigidBody2D* other) {
        if (!self || !other) return;
        Entity* otherEnt = other->getOwner();
        if (!otherEnt || otherEnt == self) return;
        if (!self->isAlive() || !otherEnt->isAlive()) return;

        resolve(self, otherEnt);
        resolve(otherEnt, self);
    }
}

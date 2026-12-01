//
// Created by seer on 01/12/26.
//

#include "RigidBody.h"

#include "Core/ECS/Entity.h"

void AGPEngine::RigidBody::onAttach(Entity *entity) {
    Component::onAttach(entity);
    // Check if the entity has any Collider components and use the first
    if (auto* collider = entity->getComponentOfType<Collider>()) {
        m_collider = collider;
    }
}

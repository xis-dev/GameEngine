//
// Created by seer on 11/25/26.
//

#include "../../../include/AGP_Engine/Core/ECS/Entity.h"

#include <ranges>

using namespace AGPEngine;


Entity::Entity()
{
    m_alive = true;
    transform = addComponent<Transform2D>();
    // Failed to add transform, entity is invalid and as such, dead
    if (!transform) m_alive = false;
}


void Entity::begin(const Level &level) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->onBegin(level);
    }
}

void Entity::update(float deltaTime)
{
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
       component->update(deltaTime);
    }
}

void Entity::fixedUpdate(float fixedTime) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->fixedUpdate(fixedTime);
    }
}

void Entity::destroy()
{
    m_alive = false;
    for (const auto& c: m_components | std::ranges::views::values) {
        c->onDestroy();
    }

    //TODO: Clean class from memory
}

bool Entity::isAlive() const {
    return m_alive;
}

void Entity::sensorTouchBegin(RigidBody2D *other) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->onSensorTouchBegin(other);
    }
}

void Entity::sensorTouchEnd(RigidBody2D *other) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->onSensorTouchEnd(other);
    }
}

void Entity::contactBegin(RigidBody2D *other) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->onContactBegin(other);
    }
}

void Entity::contactEnd(RigidBody2D *other) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->onContactEnd(other);
    }
}

void Entity::contactHit(RigidBody2D *other) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        if (!component->m_enabled) return;
        component->onContactHit(other);
    }
}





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


void Entity::begin(Level &level) {
    if (!m_alive || m_begun) return;
    m_begun = true;
    m_level = &level;
    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->onBegin(level);
    }
}

void Entity::update(float deltaTime)
{
    if (!m_alive) return;
    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->update(deltaTime);
    }
}

void Entity::fixedUpdate(float fixedTime) {
    if (!m_alive) return;

    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->fixedUpdate(fixedTime);
    }
}

void Entity::destroy()
{
    m_alive = false;
    for (const auto& c: m_components | std::ranges::views::values) {
        c->disable();
        c->onDestroy();
    }

    //TODO: Clean class from memory
}

bool Entity::isAlive() const {
    return m_alive;
}

void Entity::sensorTouchBegin(RigidBody2D *other) {
    if (!m_alive) return;

    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->onSensorTouchBegin(other);
    }
}

void Entity::sensorTouchEnd(RigidBody2D *other) {
    if (!m_alive) return;

    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->onSensorTouchEnd(other);
    }
}

void Entity::contactBegin(RigidBody2D *other) {
    if (!m_alive) return;

    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->onContactBegin(other);
    }
}

void Entity::contactEnd(RigidBody2D *other) {
    if (!m_alive) return;

    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->onContactEnd(other);
    }
}

void Entity::contactHit(RigidBody2D *other) {
    if (!m_alive) return;

    m_cachedSnapshot.clear();
    for (auto &comp: m_components | std::views::values) m_cachedSnapshot.push_back(comp.get());
    for (auto* comp: m_cachedSnapshot) {
        if (!comp->m_enabled) continue;
        comp->onContactHit(other);
    }
}





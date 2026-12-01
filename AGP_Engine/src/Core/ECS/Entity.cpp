//
// Created by seer on 11/25/26.
//

#include "../../../include/AGP_Engine/Core/ECS/Entity.h"

#include <ranges>

using namespace AGPEngine;


Entity::Entity(bool addTransform)
{
    if (addTransform)
    {
        transform = addComponent<Transform>();
    }
    m_alive = true;
}

template<>
void Entity::removeComponent<Transform>() {
    std::cerr << "AGP_ENGINE::ENTITY: Cannot remove transform component. Request will be ignored.\n";
}

void Entity::begin(const Level &level) {
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
        component->onBegin(TODO);
    }
}

void Entity::update(float deltaTime)
{
    if (!m_alive) return;
    for (const auto& component: m_components | std::ranges::views::values) {
       component->update(deltaTime);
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





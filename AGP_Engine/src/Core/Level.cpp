//
// Created by seer on 11/5/26.
//

#include "../../include/AGP_Engine/Core/Level.h"
#include <algorithm>

AGPEngine::Entity * AGPEngine::Level::createEntity(const std::optional<std::string> &name)  {
    auto ent = std::unique_ptr<Entity>(new Entity());
    Entity* rawPtr = ent.get();                    // stable address, unique_ptr owns it
    if (name.has_value()) m_namedEntities[*name] = rawPtr;
    m_entitiesToBeCreated.push_back(std::move(ent));
    return rawPtr;
}

AGPEngine::Entity * AGPEngine::Level::getEntity(const std::string &name) {
    // TODO: Because of the weird state of naming things, its a double find, i will remove this later

    auto entIt = m_namedEntities.find(name);
    return entIt != m_namedEntities.end() && entIt->second->isAlive() ? entIt->second : nullptr;
}

void AGPEngine::Level::begin() {

    m_begun = true;
    m_physicsWorld = std::make_unique<PhysicsWorld2D>(m_physicsWorldDescriptor);
    onGameBegin();
    createStagedEntities();
}

void AGPEngine::Level::fixedUpdate(float fixedTime) {

    m_physicsWorld->fixedUpdate(*this, fixedTime);
    for (const auto& ent: m_entities) {
        ent->fixedUpdate(fixedTime);
    }
    onFixedUpdate(fixedTime);
}

void AGPEngine::Level::updateEnd() {

    createStagedEntities();
    // Remove from named ent list first then main
    std::erase_if(m_namedEntities, [](const auto& namePair) {return !namePair.second->isAlive();});
    std::erase_if(m_entities, [](const auto& entPtr) {return !entPtr->isAlive();});
}

void AGPEngine::Level::destroyEntity(Entity *entity) {
    if (!entity) return;
    entity->destroy();
}

AGPEngine::PhysicsWorld2D & AGPEngine::Level::getPhysicsWorld() const {
    return *m_physicsWorld;
}

void AGPEngine::Level::createStagedEntities() {

    // Add the new entities that are to be created
    // while loop incase entity begin function creates more entities
    while (!m_entitiesToBeCreated.empty()) {
        auto ents = std::move(m_entitiesToBeCreated);
        m_entitiesToBeCreated.clear();
        for (auto& e: ents) {
            auto* rawPtr = e.get();
            // Add to the actual entity list
            m_entities.push_back(std::move(e));
            rawPtr->begin(*this);
        }
    }
}

#pragma once

#include <memory>

#include "Window.h"
#include "ECS/Entity.h"

#include <vector>

namespace AGPEngine {

    class Level {

    public:
        virtual ~Level() = default;

        Level() = default;
        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        Level(Level&& l) noexcept = default;
        Level& operator=(Level&& l) noexcept = default;

        Entity* createEntity(const std::optional<std::string>& name = {});
        Entity* getEntity(const std::string& name);

        const std::vector<std::unique_ptr<Entity>>& getEntities() const {return m_entities;}

        // Anything to be done prior to running the level, can be used to create resources as they cannot be loaded in during runtime
        virtual void preBeginGame(){}

        // TODO: Gets changed to delegate
        virtual void onGameBegin() {
            for (const auto& entity: m_entities) {
                entity->begin();
            }
        }

        //virtual void updateBegin();

        virtual void update(float deltaTime) {
            for (const auto& ent: m_entities) {
                ent->update(deltaTime);
            }
        }

        // TODO: Consider if this should be overridable or not, its mainly to actually remove entities that are to be destroyed
        void updateEnd();

        void destroyEntity(Entity* entity);
    private:
        std::vector<std::unique_ptr<Entity>> m_entities{};
        std::unordered_map<std::string, Entity*> m_namedEntities{};
        std::vector<Entity*> m_entitiesToBeDestroyed{};
        //std::unordered_map<std::iterator<>>
    };
}

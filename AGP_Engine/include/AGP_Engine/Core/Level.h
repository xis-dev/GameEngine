#pragma once

#include <memory>
#include <optional>

#include "Window.h"
#include "ECS/Entity.h"

#include <vector>

#include "AGP_Engine/Physics/PhysicsWorld2D.h"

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

        void begin();

        // Anything to be done prior to running the level, can be used to create resources as they cannot be loaded in during runtime
        virtual void preBeginGame(){}

        virtual void onGameBegin() {}

        //virtual void updateBegin();

        void update(float deltaTime) {
            for (const auto& ent: m_entities) {
                ent->update(deltaTime);
            }
           onUpdate(deltaTime);
        }

        virtual void onUpdate(float deltaTime) {}

       virtual void fixedUpdate(float fixedTime) {
            m_physicsWorld->fixedUpdate(*this, fixedTime);
            for (const auto& ent: m_entities) {
                ent->fixedUpdate(fixedTime);
            }
            onFixedUpdate(fixedTime);
        }

        virtual void onFixedUpdate(float fixedTime) {
        }

        // TODO: Consider if this should be overridable or not, its mainly to actually remove entities that are to be destroyed
        void updateEnd();

        void destroyEntity(Entity* entity);

        PhysicsWorld2D& getPhysicsWorld() const;

    protected:
        PhysicsWorldDesc m_physicsWorldDescriptor{};
    private:

        std::vector<std::unique_ptr<Entity>> m_entities{};
        std::unordered_map<std::string, Entity*> m_namedEntities{};
        std::vector<Entity*> m_entitiesToBeDestroyed{};
        // TODO: Defer entity creation
        std::vector<std::unique_ptr<Entity>> m_entitiesToBeCreated{};

        std::unique_ptr<PhysicsWorld2D> m_physicsWorld{nullptr};

        bool m_begun{false};
    };
}

#pragma once

#include "Components/Component.h"
#include "Components/Transform2D.h"

#include <iostream>
#include <unordered_map>
#include <forward_list>
#include <memory>
namespace AGPEngine {
    class RigidBody2D;

    class Level;

    class Entity final {
        // Friend Level so it can access the constructor
        friend Level;

    private:
        // Private constructor, only level should be able to create entities
        Entity();

    public:
        virtual ~Entity() = default;


        Transform2D* transform{nullptr};

        template <typename C, typename... Args>
        requires std::is_constructible_v<C, Args...> &&
            std::derived_from<C, Component>
        C* addComponent(Args&&... args) {

            if (!m_alive) return nullptr;
            // Let it override last component but issue warning
            if (m_components.contains(Component::GetID<C>())) {
                std::cerr << "AGP_ENGINE::ENTITY: Warning: Overriding already existing component with this definition. Duplicate Component?\n";
            }
            //Split the Component setup. I feel it works the same way, but is more readable
            auto component = std::make_unique<C>(std::forward<Args>(args)...);
            C* out = component.get();
            // attach() sets m_owner before calling onAttach
            out->attach(this);

            m_components[Component::GetID<C>()] = std::move(component);

            if (m_begun && m_level) out->onBegin(*m_level);
            return out;
        }

        template <typename C>
        requires std::derived_from<C, Component>
        const C* getComponent() const {
            if (!m_alive) return nullptr;
            if (!m_components.contains(Component::GetID<C>())) return nullptr;

            auto it = m_components.find(Component::GetID<C>());
            if (it == m_components.end()) return nullptr;

            return static_cast<const C*>(it->second.get());
        }

        template <typename C>
        requires std::derived_from<C, Component>
        C* getComponent() {
            if (!m_alive) return nullptr;
            if (!m_components.contains(Component::GetID<C>())) return nullptr;

            return static_cast<C*>(m_components[Component::GetID<C>()].get());
        }

        // Gets the first component that's derived from a given C
        // More expensive than normal get and should be used sparingly
        template <typename C>
        requires std::derived_from<C, Component>
        const C* getComponentOfType() const{
            if (!m_alive) return nullptr;
            auto compIt = std::ranges::find_if(m_components, [](const auto& compPair) {
                return dynamic_cast<C*>(compPair.second.get()) != nullptr;
            });
            if (compIt != m_components.end()) {
                return static_cast<C*>(compIt->second.get());
            }

            return nullptr;
        }

        template <typename C>
        requires std::derived_from<C, Component>
        C* getComponentOfType() {

            if (!m_alive) return nullptr;
            auto compIt = std::ranges::find_if(m_components, [](const auto& compPair) {
                return dynamic_cast<C*>(compPair.second.get()) != nullptr;
            });
            if (compIt != m_components.end()) {
                return static_cast<C*>(compIt->second.get());
            }

            return nullptr;
        }

        // TODO: Ideally would use bitmask
        template <typename C>
        requires std::derived_from<C, Component>
        bool hasComponent() const {
            if (!m_alive) return false;
            return m_components.contains(Component::GetID<C>());
        }

        template <typename C>
        requires std::derived_from<C, Component>
        void removeComponent() {
            if (!m_alive) return;
            m_components.erase(Component::GetID<C>());
        }


        void begin(Level &level);
        void update(float deltaTime);
        void fixedUpdate(float fixedTime);
        void destroy();

        bool isAlive() const;

        // Collision "events"
        void sensorTouchBegin(RigidBody2D* other);
        void sensorTouchEnd(RigidBody2D* other);
        void contactBegin(RigidBody2D* other);
        void contactEnd(RigidBody2D* other);
        void contactHit(RigidBody2D* other);

        [[nodiscard]] bool isBegun() const { return m_begun; }
        [[nodiscard]] const Level* getLevel() const { return m_level; }

    private:
        bool m_begun{false};
        const Level* m_level{nullptr};
        // Temporary unordered map, just want this up for SpriteRenderer component to be started
        std::unordered_map<ComponentID, std::unique_ptr<Component>> m_components{};

        bool m_alive{};
        bool m_toBeDestroyed{};

        // Snapshot for iterating across components incase any are added or removed
        // Cached to reduce allocations
        std::vector<Component*> m_cachedSnapshot{};
    };

    // Removal specialization so transform is not removable
    template<>
    void Entity::removeComponent<Transform2D>() = delete;
}

#pragma once

#include "Components/Component.h"
#include "Components/Transform.h"

#include <iostream>
#include <unordered_map>
#include <forward_list>
#include <memory>
namespace AGPEngine {

    class Level;

    class Entity final {
        // Friend Level so it can access the constructor
        friend Level;

    private:
        // Private constructor, only level should be able to create entities
        explicit Entity(bool addTransform = true);

    public:
        virtual ~Entity() = default;

        Transform* transform{nullptr};

        template <typename C, typename... Args>
        requires std::derived_from<C, Component> &&
            std::is_constructible_v<C, Args...>
        C* addComponent(Args&&... args) {

            // Let it override last component but issue warning
            if (m_components.contains(Component::GetID<C>())) {
                std::cerr << "AGP_ENGINE::ENTITY: Warning: Overriding already existing component with this definition. Duplicate Component?\n";
            }
            //Split the Component setup. I feel it works the same way, but is more readable
            auto component = std::make_unique<C>(std::forward<Args>(args)...);
            C* out = component.get();
            out->onAttach(this);

            m_components[Component::GetID<C>()] = std::move(component);
            return out;
        }

        template <typename C>
        requires std::derived_from<C, Component>
        const C* getComponent() const {
            if (!m_components.contains(Component::GetID<C>())) return nullptr;

            auto it = m_components.find(Component::GetID<C>());
            if (it == m_components.end()) return nullptr;

            return static_cast<const C*>(it->second.get());
        }

        template <typename C>
        requires std::derived_from<C, Component>
        C* getComponent() {
            if (!m_components.contains(Component::GetID<C>())) return nullptr;

            return static_cast<C*>(m_components[Component::GetID<C>()].get());
        }

        // Gets the first component that's derived from a given C
        // More expensive than normal get and should be used sparingly
        template <typename C>
        requires std::derived_from<C, Component>
        const C* getComponentOfType() const{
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
        bool hasComponent() const {
            return m_components.contains(Component::GetID<C>());
        }

        template <typename C>
        requires std::derived_from<C, Component>
        void removeComponent() {
            m_components.erase(Component::GetID<C>());
        }

        // Removal specialization so transform is not removable
        template<>
        void removeComponent<Transform>();


        void begin(const Level &level);
        void update(float deltaTime);
        void destroy();

        bool isAlive() const;

    private:
        // Temporary unordered map, just want this up for SpriteRenderer component to be started
        std::unordered_map<ComponentID, std::unique_ptr<Component>> m_components{};

        bool m_alive{};
        bool m_toBeDestroyed{};

    };

}

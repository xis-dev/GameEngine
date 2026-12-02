#pragma once
#include <concepts>
#include <cstdint>


// TODO: Actual ECS, using map of components for now
// Specialized template def takes priority
// #define AGP_ENGINE_REGISTER_COMPONENT(x) \
//     namespace AGPEngine { \
//     template<> \
//     class ComponentSubsystem<x> {\
//     static constexpr bool registered = true; } \
// }
//
// namespace AGPEngine {
//     struct Component {
//
//     };
//
//     template<typename C>
//     requires std::derived_from<C, Component>
//     class ComponentSubsystem {
//         static constexpr bool registered = false;
//
//     };
//
//     template <typename C>
//     inline constexpr bool is_registered_component_v = ComponentSubsystem<C>::registered;
// }

namespace AGPEngine {
    class RigidBody2D;
    class Level;
    class Entity;
    using ComponentID = uint32_t;
    struct Component {

        friend Entity;

        Component() = default;
        Component(const Component&) = delete;
        Component& operator=(const Component&) = delete;


        Component(Component&& c) noexcept = delete;
        Component& operator=(Component&& c) noexcept = delete;

        template <typename C>
        requires std::derived_from<C, Component>
        static ComponentID GetID() {
            // Create next id once for each definition
            // TODO: Will likely use bitmasks instead
            static ComponentID outID = nextID++;
            return outID;
        }
        virtual ~Component() = default;

        virtual void onAttach(Entity* entity) {}
        virtual void onEnable(){}
        virtual void onDisable(){}
        virtual void onBegin(const Level& level) {}
        virtual void update(float deltaTime) {}
        virtual void fixedUpdate(float fixedTime){}
        virtual void onDestroy() {}

        // Collision "events"
        virtual void onSensorTouchBegin(RigidBody2D* other){}
        virtual void onSensorTouchEnd(RigidBody2D* other){}
        virtual void onContactBegin(RigidBody2D* other){}
        virtual void onContactEnd(RigidBody2D* other){}
        virtual void onContactHit(RigidBody2D * other){}

        void enable(){m_enabled = true; onEnable();}
        void disable(){m_enabled = false; onDisable();}

        [[nodiscard]] Entity* getOwner() const {return m_owner;}
        [[nodiscard]] bool isEnabled() const {return m_enabled;}
    protected:
        Entity* m_owner{nullptr};
        bool m_enabled{true};
    private:
        static ComponentID nextID;


        void attach(Entity* entity) {
            m_owner = entity;
            onAttach(entity);
            enable();
        }

    };

    inline ComponentID Component::nextID = 0;
}



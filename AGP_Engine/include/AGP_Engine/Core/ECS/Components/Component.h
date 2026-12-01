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
    class Level;
    class Entity;
    using ComponentID = uint32_t;
    struct Component {

        friend Entity;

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
        virtual void onBegin(const Level& level) {}
        virtual void update(float deltaTime) {}
        virtual void onDestroy() {}

        [[nodiscard]] Entity* getOwner() const {return m_owner;}
    protected:
        Entity* m_owner{nullptr};
    private:
        static ComponentID nextID;

        void attach(Entity* entity) {
            m_owner = entity;
            onAttach(entity);
        }
    };

    inline ComponentID Component::nextID = 0;
}



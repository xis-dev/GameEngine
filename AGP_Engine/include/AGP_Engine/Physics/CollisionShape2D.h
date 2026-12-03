#pragma once

#include <algorithm>

#include "AGP_Engine/Physics/CollisionLayer.h"
#include "box2d/types.h"

namespace AGPEngine {
    class RigidBody2D;

    class CollisionShape2D {
    public:
        struct Settings {
            float density{1.0f};
            CollisionFilter collisionFilter{};
            bool enableCustomFiltering{};
            bool isSensor{};
            bool enableSensorEvents{};
            bool enableContactEvents{};
            bool enableHitEvents{};
            bool enablePreSolveEvents{};
            bool invokeContactCreation{true};
            bool updateBodyMass{true};
            void* userData{};

            static bool RequiresRecreation(const Settings& from, const Settings& to);
            bool operator==(const Settings&) const = default;
        };

        virtual ~CollisionShape2D() = default;

        void changeSettings(const Settings& settings);
        [[nodiscard]] const Settings& getSettings() const { return m_settings; }
        void setCollisionLayer(CollisionLayer layer);
        void setCollidesWith(CollisionLayerMask layers);

    protected:
        CollisionShape2D() = default;
        explicit CollisionShape2D(const b2Polygon& polygon) : m_polygon(polygon) {}
        void setPolygon(const b2Polygon& polygon);

    private:
        friend class RigidBody2D;

        static b2ShapeDef toB2d(const Settings& settings);
        [[nodiscard]] const b2Polygon& getNativePolygon() const { return m_polygon; }

        RigidBody2D* m_rigidBody{};
        b2Polygon m_polygon{};
        Settings m_settings{};
    };
}

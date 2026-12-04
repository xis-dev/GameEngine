#pragma once

#include "box2d/types.h"

namespace AGPEngine {
    class RigidBody2D;

    // Collision geometry only. Filtering and contact behavior are configured on RigidBody2D.
    class CollisionShape2D {
    public:
        virtual ~CollisionShape2D() = default;

    protected:
        CollisionShape2D() = default;
        explicit CollisionShape2D(const b2Polygon& polygon) : m_polygon(polygon) {}
        void setPolygon(const b2Polygon& polygon);

    private:
        friend class RigidBody2D;

        [[nodiscard]] const b2Polygon& getNativePolygon() const { return m_polygon; }

        RigidBody2D* m_rigidBody{};
        b2Polygon m_polygon{};
    };
}

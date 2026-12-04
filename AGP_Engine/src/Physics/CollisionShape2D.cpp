#include "AGP_Engine/Physics/CollisionShape2D.h"

#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"

namespace AGPEngine {
    void CollisionShape2D::setPolygon(const b2Polygon& polygon) {
        m_polygon = polygon;
        if (m_rigidBody) m_rigidBody->onCollisionShapeGeometryChanged(this, m_polygon);
    }
}

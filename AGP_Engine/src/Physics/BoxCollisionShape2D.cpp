#include "AGP_Engine/Physics/BoxCollisionShape2D.h"

namespace AGPEngine {
    BoxCollisionShape2D::BoxCollisionShape2D(float halfWidth, float halfHeight)
        : CollisionShape2D(b2MakeBox(halfWidth, halfHeight)),
          m_halfWidth(halfWidth),
          m_halfHeight(halfHeight) {}

    void BoxCollisionShape2D::resize(float halfWidth, float halfHeight) {
        if (halfWidth == m_halfWidth && halfHeight == m_halfHeight) return;

        m_halfWidth = halfWidth;
        m_halfHeight = halfHeight;
        setPolygon(b2MakeBox(m_halfWidth, m_halfHeight));
    }
}

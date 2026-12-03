//
// Created by seer on 02/12/26.
//

#include "../../../../include/AGP_Engine/Core/ECS/Components/BoxCollider2D.h"

using namespace AGPEngine;
BoxCollider2D::BoxCollider2D(float halfWidth, float halfHeight):
    m_halfWidth(halfWidth), m_halfHeight(halfHeight)
{
    // No broadcast here, nothing can be bound yet
    m_box2dPolygon = b2MakeBox(m_halfWidth, m_halfHeight);
}

void BoxCollider2D::resize(float halfWidth, float halfHeight) {
    if (halfWidth == m_halfWidth && halfHeight == m_halfHeight) return;

    m_halfWidth = halfWidth;
    m_halfHeight = halfHeight;
    m_box2dPolygon = b2MakeBox(m_halfWidth, m_halfHeight);
    notifyGeometryChanged();
}

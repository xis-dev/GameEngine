#include "AGP_Engine/Physics/CollisionShape2D.h"

#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"

#include "box2d/types.h"

using namespace AGPEngine;

struct CollisionShape2D::Impl {
    Impl() = default;

    void setPolygon(const b2Polygon& polygon);

    b2Polygon m_polygon{};
};

void CollisionShape2D::Impl::setPolygon(const b2Polygon &polygon) {
    m_polygon = polygon;
}

CollisionShape2D::CollisionShape2D(): m_impl(std::make_unique<Impl>()){}

CollisionShape2D::~CollisionShape2D() = default;

void CollisionShape2D::updateBody() {
    if (m_rigidBody) m_rigidBody->onCollisionShapeGeometryChanged(this);
}

void CollisionShape2D::setBody(RigidBody2D *body) {
    m_rigidBody = body;
}

const b2Polygon & CollisionShape2D::getNativePolygon() const {
    return m_impl->m_polygon;
}

BoxCollisionShape2D::BoxCollisionShape2D(float halfWidth, float halfHeight)
    :m_halfWidth(halfWidth),
     m_halfHeight(halfHeight) {
    buildPolygon();
}

void BoxCollisionShape2D::resize(float halfWidth, float halfHeight) {
    if (halfWidth == m_halfWidth && halfHeight == m_halfHeight) return;

    m_halfWidth = halfWidth;
    m_halfHeight = halfHeight;
}
void BoxCollisionShape2D::buildPolygon() {
    m_impl->setPolygon(b2MakeBox(m_halfWidth, m_halfHeight));
    updateBody();
}

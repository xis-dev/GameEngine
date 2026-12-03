#include "AGP_Engine/Physics/CollisionShape2D.h"

#include "AGP_Engine/Core/ECS/Components/RigidBody2D.h"

namespace AGPEngine {
    namespace {
        b2Filter toB2dFilter(const CollisionFilter& filter) {
            return b2Filter{
                .categoryBits = CollisionLayerMask{filter.layer}.bits(),
                .maskBits = filter.collidesWith.bits(),
                .groupIndex = 0
            };
        }
    }

    b2ShapeDef CollisionShape2D::toB2d(const Settings& settings) {
        auto shapeDef = b2DefaultShapeDef();
        shapeDef.density = settings.density;
        shapeDef.filter = toB2dFilter(settings.collisionFilter);
        shapeDef.enableCustomFiltering = settings.enableCustomFiltering;
        shapeDef.isSensor = settings.isSensor;
        shapeDef.enableSensorEvents = settings.enableSensorEvents;
        shapeDef.enableContactEvents = settings.enableContactEvents;
        shapeDef.enableHitEvents = settings.enableHitEvents;
        shapeDef.enablePreSolveEvents = settings.enablePreSolveEvents;
        shapeDef.invokeContactCreation = settings.invokeContactCreation;
        shapeDef.updateBodyMass = settings.updateBodyMass;
        shapeDef.userData = settings.userData;
        return shapeDef;
    }

    bool CollisionShape2D::Settings::RequiresRecreation(const Settings& from, const Settings& to) {
        return from.isSensor != to.isSensor ||
               from.enableCustomFiltering != to.enableCustomFiltering ||
               from.invokeContactCreation != to.invokeContactCreation;
    }

    void CollisionShape2D::changeSettings(const Settings& settings) {
        if (m_settings == settings) return;
        const Settings previous = m_settings;
        m_settings = settings;
        if (m_rigidBody) m_rigidBody->onCollisionShapeSettingsChanged(this, previous, m_settings);
    }

    void CollisionShape2D::setCollisionLayer(CollisionLayer layer) {
        Settings settings = m_settings;
        settings.collisionFilter.layer = layer;
        changeSettings(settings);
    }

    void CollisionShape2D::setCollidesWith(CollisionLayerMask layers) {
        Settings settings = m_settings;
        settings.collisionFilter.collidesWith = layers;
        changeSettings(settings);
    }

    void CollisionShape2D::setPolygon(const b2Polygon& polygon) {
        m_polygon = polygon;
        if (m_rigidBody) m_rigidBody->onCollisionShapeGeometryChanged(this, m_polygon);
    }
}

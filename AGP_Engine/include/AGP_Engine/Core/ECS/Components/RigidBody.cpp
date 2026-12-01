//
// Created by seer on 01/12/26.
//

#include "RigidBody.h"

#include "box2d/box2d.h"
#include "box2d/types.h"
#include "Core/Engine.h"
#include "Core/ECS/Entity.h"


b2Filter AGPEngine::Collider::Filter::ToB2d(const Filter &filter) {
    return b2Filter {
        .categoryBits = filter.categoryBits,
        .maskBits = filter.maxBits,
        .groupIndex = filter.groupIndex
    };
}

AGPEngine::Collider::Filter AGPEngine::Collider::Filter::FromB2d(const b2Filter &filter) {
    return Filter {
        .categoryBits = filter.categoryBits,
        .maxBits = filter.maskBits,
        .groupIndex = filter.groupIndex
    };
}

AGPEngine::Collider::Settings AGPEngine::Collider::Settings::FromB2d(const b2ShapeDef &def) {
    return Settings {
        .density = def.density,
        .filter = Filter::FromB2d(def.filter),
        .enableCustomFiltering = def.enableCustomFiltering,
        .isSensor = def.isSensor,
        .enableSensorEvents = def.enableSensorEvents,
        .enableContactEvents = def.enableContactEvents,
        .enableHitEvents = def.enableHitEvents,
        .enablePreSolveEvents = def.enablePreSolveEvents,
        .invokeContactCreation = def.invokeContactCreation,
        .updateBodyMass = def.updateBodyMass,
        .userData = def.userData
    };
}

b2ShapeDef AGPEngine::Collider::Settings::ToB2d(const Settings &settings) {
    auto outDef = b2DefaultShapeDef();
    outDef.density = settings.density;
    outDef.filter = Filter::ToB2d(settings.filter);
    outDef.enableCustomFiltering = settings.enableCustomFiltering;
    outDef.isSensor = settings.isSensor;
    outDef.enableSensorEvents = settings.enableSensorEvents;
    outDef.enableContactEvents = settings.enableContactEvents;
    outDef.enableHitEvents = settings.enableHitEvents;
    outDef.enablePreSolveEvents = settings.enablePreSolveEvents;
    outDef.invokeContactCreation = settings.invokeContactCreation;
    outDef.updateBodyMass = settings.updateBodyMass;
    outDef.userData = settings.userData;
    return outDef;
}

void AGPEngine::Collider::setSettings(const Settings &settings) {
    m_settings = settings;
}

void AGPEngine::Collider::changeSettings(const Settings &settings) {

    // Settings unchanged so leave as be
    if (m_settings == settings) return;

    const bool needsRecreation =
        m_settings.isSensor != settings.isSensor ||
        m_settings.invokeContactCreation != settings.invokeContactCreation ||
        m_settings.updateBodyMass != settings.updateBodyMass;

    m_settings.density = m_settings.density != settings.density ? settings.density : m_settings.density;
    m_settings.filter = m_settings.filter != settings.filter ? settings.filter : m_settings.filter;
    m_settings.enableCustomFiltering = m_settings.enableCustomFiltering != settings.enableCustomFiltering ? settings.enableCustomFiltering : m_settings.enableCustomFiltering;
    m_settings.isSensor = m_settings.isSensor != settings.isSensor ? settings.isSensor: m_settings.isSensor;

    m_settings.enableSensorEvents = m_settings.enableSensorEvents != settings.enableSensorEvents ? settings.enableSensorEvents : m_settings.enableSensorEvents;
    m_settings.enableContactEvents = m_settings.enableContactEvents != settings.enableContactEvents ? settings.enableContactEvents : m_settings.enableContactEvents;
    m_settings.enableHitEvents = m_settings.enableHitEvents != settings.enableHitEvents ? settings.enableHitEvents : m_settings.enableHitEvents;
    m_settings.enablePreSolveEvents = m_settings.enablePreSolveEvents != settings.enablePreSolveEvents ? settings.enablePreSolveEvents : m_settings.enablePreSolveEvents;

    m_settings.invokeContactCreation = m_settings.invokeContactCreation != settings.invokeContactCreation ? settings.invokeContactCreation : m_settings.invokeContactCreation;
    m_settings.updateBodyMass = m_settings.updateBodyMass != settings.updateBodyMass ? settings.updateBodyMass : m_settings.updateBodyMass;
    m_settings.userData = m_settings.userData != settings.userData ? settings.userData : m_settings.userData;

    OnSettingsChanged.broadcast(m_settings, needsRecreation);

}

AGPEngine::PhysicsMaterial::PhysicsMaterial() {
    *this = FromB2d(b2DefaultSurfaceMaterial());
}

b2SurfaceMaterial AGPEngine::PhysicsMaterial::ToB2d(const PhysicsMaterial &mat) {

    b2SurfaceMaterial m = b2DefaultSurfaceMaterial();
    m.friction          = mat.friction;
    m.restitution       = mat.restitution;
    m.rollingResistance = mat.rollingResistance;
    m.tangentSpeed      = mat.tangentSpeed;
    m.userMaterialId    = mat.userMaterialId;
    m.customColor       = mat.customColor;
    return m;
}

AGPEngine::PhysicsMaterial AGPEngine::PhysicsMaterial::FromB2d(const b2SurfaceMaterial &mat) {
    PhysicsMaterial out{};
    out.friction = mat.friction;
    out.restitution = mat.restitution;
    out.rollingResistance = mat.rollingResistance;
    out.tangentSpeed = mat.tangentSpeed;
    out.userMaterialId = mat.userMaterialId;
    out.customColor = mat.customColor;
    return out;
}

AGPEngine::RigidBody::MotionLocks AGPEngine::RigidBody::MotionLocks::b2dToMotionLocks(const b2MotionLocks &locks) {
    return MotionLocks{
        .linearX  = locks.linearX,
        .linearY  = locks.linearY,
        .angularZ = locks.angularZ
    };
}

b2MotionLocks AGPEngine::RigidBody::MotionLocks::MotionLocksTob2d(const MotionLocks &locks) {
    return b2MotionLocks{
        .linearX  = locks.linearX,
        .linearY  = locks.linearY,
        .angularZ = locks.angularZ
    };
}

void AGPEngine::RigidBody::onAttach(Entity *entity) {
    Component::onAttach(entity);
    // Check if the entity has any Collider components and use the first
    if (auto* collider = entity->getComponentOfType<Collider>()) {
        setCollider(collider);
    }
    if (entity->transform) m_transform = entity->transform;
}

void AGPEngine::RigidBody::onBegin(const Level& level) {
    Component::onBegin(level);
    if (!m_collider || !m_transform) return;

   b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type = BodyTypeToBox2D(m_type);
    const auto& pos = m_transform->getPosition();
    bodyDef.position = b2Pos{pos.x, pos.y};

    m_box2dBodyId = b2CreateBody(level.getPhysicsWorld().getNativeWorldId(), &bodyDef);

    b2ShapeDef shapeDef = b2DefaultShapeDef();
    shapeDef.density = m_density;
    shapeDef.material.friction = m_friction;

    m_box2dShapeId = b2CreatePolygonShape(m_box2dBodyId, &shapeDef, &m_collider->getNativePolygon());
}

void AGPEngine::RigidBody::changeBodyType(BodyType type) {
    m_type = type;
    b2Body_SetType(m_box2dBodyId, BodyTypeToBox2D(type));
}

AGPEngine::RigidBody::BodyType AGPEngine::RigidBody::getBodyType() const {
    return m_type;
}

void AGPEngine::RigidBody::setCollider(Collider *collider) {
    ColliderSettingsBinding.unbind();
    m_collider = collider;
    m_collider->OnSettingsChanged.bindScoped(this, &RigidBody::onColliderSettingsChanged);
    // TODO: Rebuild body
}

void AGPEngine::RigidBody::setMotionLocks(const MotionLocks &locks) {
    m_motionLocks = locks;
    b2Body_SetMotionLocks(m_box2dBodyId, MotionLocks::MotionLocksTob2d(locks));
}

const AGPEngine::RigidBody::MotionLocks & AGPEngine::RigidBody::getMotionLocks() const {
    return m_motionLocks;
}

void AGPEngine::RigidBody::setPhysicsMaterial(const PhysicsMaterial &mat) {
    m_material = mat;
    auto b2Mat = PhysicsMaterial::ToB2d(mat);
    b2Shape_SetSurfaceMaterial(m_box2dShapeId, &b2Mat);
}

const AGPEngine::PhysicsMaterial & AGPEngine::RigidBody::getPhysicsMaterial() const {
    return m_material;
}

b2BodyType AGPEngine::RigidBody::BodyTypeToBox2D(BodyType type) {
    switch (type) {
        case BodyType::Static:
            return b2_staticBody;

        case BodyType::Dynamic:
            return b2_dynamicBody;

        case BodyType::Kinematic:
            return b2_kinematicBody;

        default:
            throw std::invalid_argument("AGP_ENGINE::RIGIDBODY: Unsupported body type while attempting to obtain equivalent Box2D body type.");
    }
}

void AGPEngine::RigidBody::onColliderSettingsChanged(const Collider::Settings &settings, bool recreate) {
    b2ShapeDef shapeDef = Collider::Settings::ToB2d(settings);
    if (recreate) {
        
    }
}

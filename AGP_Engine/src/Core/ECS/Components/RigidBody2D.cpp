//
// Created by seer on 01/12/26.
//

#include "../../../../include/AGP_Engine/Core/ECS/Components/RigidBody2D.h"

#include <stdexcept>

#include "box2d/box2d.h"
#include "box2d/types.h"
#include "Core/Level.h"
#include "Core/ECS/Entity.h"
#include "Physics/PhysicsWorld2D.h"

using namespace AGPEngine;

namespace {
    b2Filter toB2dFilter(const CollisionFilter& filter) {
        return b2Filter{
            .categoryBits = CollisionLayerMask{filter.layer}.bits(),
            .maskBits = filter.collidesWith.bits(),
            .groupIndex = 0
        };
    }

    b2ShapeDef toB2dShapeDef(const RigidBody2D::CollisionSettings& settings) {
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
}


b2SurfaceMaterial PhysicsMaterial::ToB2d(const PhysicsMaterial &mat) {
    b2SurfaceMaterial m = b2DefaultSurfaceMaterial();
    m.friction          = mat.friction;
    m.restitution       = mat.restitution;
    m.rollingResistance = mat.rollingResistance;
    m.tangentSpeed      = mat.tangentSpeed;
    m.userMaterialId    = mat.userMaterialId;
    m.customColor       = mat.customColor;
    return m;
}

PhysicsMaterial PhysicsMaterial::FromB2d(const b2SurfaceMaterial &mat) {
    PhysicsMaterial out{};
    out.friction = mat.friction;
    out.restitution = mat.restitution;
    out.rollingResistance = mat.rollingResistance;
    out.tangentSpeed = mat.tangentSpeed;
    out.userMaterialId = mat.userMaterialId;
    out.customColor = mat.customColor;
    return out;
}

b2BodyType RigidBody2D::BodyTypeToBox2D(BodyType type) {
    switch (type) {
        case BodyType::Static:    return b2_staticBody;
        case BodyType::Dynamic:   return b2_dynamicBody;
        case BodyType::Kinematic: return b2_kinematicBody;
        default:
            throw std::invalid_argument("AGP_ENGINE::RIGIDBODY: Unsupported body type while attempting to obtain equivalent Box2D body type.");
    }
}

RigidBody2D::BodyType RigidBody2D::BodyTypeFromBox2D(b2BodyType t) {
    switch (t) {
        case b2_staticBody:    return BodyType::Static;
        case b2_kinematicBody: return BodyType::Kinematic;
        case b2_dynamicBody:   return BodyType::Dynamic;
        default:
            throw std::invalid_argument("AGP_ENGINE::RIGIDBODY: Unsupported Box2D body type.");
    }
}

RigidBody2D::MotionLocks RigidBody2D::MotionLocks::FromB2d(const b2MotionLocks &locks) {
    return MotionLocks{
        .linearX  = locks.linearX,
        .linearY  = locks.linearY,
        .angularZ = locks.angularZ
    };
}

b2MotionLocks RigidBody2D::MotionLocks::ToB2d(const MotionLocks &locks) {
    return b2MotionLocks{
        .linearX  = locks.linearX,
        .linearY  = locks.linearY,
        .angularZ = locks.angularZ
    };
}

b2BodyDef RigidBody2D::Settings::ToB2d(const Settings &settings) {
    auto bodyDef = b2DefaultBodyDef();
    bodyDef.type = BodyTypeToBox2D(settings.type);
    bodyDef.position = b2Pos{settings.position.x, settings.position.y};
    bodyDef.rotation = b2Rot{ .c = settings.rotation.x, .s = settings.rotation.y };
    bodyDef.linearVelocity = b2Vec2{settings.linearVelocity.x, settings.linearVelocity.y};
    bodyDef.angularVelocity = settings.angularVelocity;
    bodyDef.linearDamping = settings.linearDamping;
    bodyDef.angularDamping = settings.angularDamping;
    bodyDef.gravityScale = settings.gravityScale;
    bodyDef.sleepThreshold = settings.sleepThreshold;
    bodyDef.safetyFactor = settings.safetyFactor;
    bodyDef.userData = settings.userData;
    bodyDef.motionLocks = MotionLocks::ToB2d(settings.motionLocks);
    bodyDef.enableSleep = settings.enableSleep;
    bodyDef.isAwake = settings.isAwake;
    bodyDef.isBullet = settings.isBullet;
    bodyDef.allowFastRotation = settings.allowFastRotation;
    bodyDef.enableContactRecycling = settings.enableContactRecycling;
    return bodyDef;
}

RigidBody2D::Settings RigidBody2D::Settings::FromB2d(const b2BodyDef& def) {
    return Settings{
        .type                   = BodyTypeFromBox2D(def.type),

        .position               = glm::vec2{ def.position.x, def.position.y },
        .rotation               = glm::vec2{ def.rotation.c, def.rotation.s },

        .linearVelocity         = glm::vec2{ def.linearVelocity.x, def.linearVelocity.y },
        .angularVelocity        = def.angularVelocity,

        .linearDamping          = def.linearDamping,
        .angularDamping         = def.angularDamping,
        .gravityScale           = def.gravityScale,
        .sleepThreshold         = def.sleepThreshold,
        .safetyFactor           = def.safetyFactor,

        .userData               = def.userData,
        .motionLocks            = MotionLocks::FromB2d(def.motionLocks),

        .enableSleep            = def.enableSleep,
        .isAwake                = def.isAwake,
        .isBullet               = def.isBullet,
        .allowFastRotation      = def.allowFastRotation,
        .enableContactRecycling = def.enableContactRecycling,
    };
}

bool RigidBody2D::Settings::RequiresRecreation(const Settings &from, const Settings &to) {
    return from.allowFastRotation != to.allowFastRotation;
}

bool RigidBody2D::CollisionSettings::RequiresRecreation(
    const CollisionSettings& from, const CollisionSettings& to) {
    return from.isSensor != to.isSensor ||
           from.enableCustomFiltering != to.enableCustomFiltering ||
           from.invokeContactCreation != to.invokeContactCreation;
}

RigidBody2D::~RigidBody2D() {
    destroyBody();
}

void RigidBody2D::onAttach(Entity *entity) {
    Component::onAttach(entity);
    m_transform = entity->transform;
}

void RigidBody2D::onBegin(const Level& level) {
    Component::onBegin(level);

    if (!m_transform && m_owner) m_transform = m_owner->transform;

    m_world = &level.getPhysicsWorld();
    rebuildBody();
}

void RigidBody2D::fixedUpdate(float fixedTime) {
    Component::fixedUpdate(fixedTime);
}

void RigidBody2D::onDestroy() {
    Component::onDestroy();
    destroyBody();
}

void RigidBody2D::onEnable() {
    Component::onEnable();
    if (hasNativeBody()) b2Body_Enable(m_box2dBodyId);
}

void RigidBody2D::onDisable() {
    Component::onDisable();
    if (hasNativeBody()) b2Body_Disable(m_box2dBodyId);
}

void RigidBody2D::updateBody() {
   if (!m_transform || !hasNativeBody()) return;

    auto position = b2Body_GetPosition(m_box2dBodyId);
    auto rotation = b2Body_GetRotation(m_box2dBodyId);
    m_transform->setPosition({
        position.x, position.y});
    m_transform->setRotation(b2Rot_GetAngle(rotation));
}


bool RigidBody2D::hasNativeBody() const {
    return b2Body_IsValid(m_box2dBodyId);
}

void RigidBody2D::setLinearVelocity(float x, float y) {
    if (!hasNativeBody()) return;
    Settings settings = m_settings;
    settings.linearVelocity = {x, y};
    changeSettings(settings);
}

void RigidBody2D::syncSettingsFromTransform() {
    if (!m_transform) return;

    const auto& pos = m_transform->getPosition();
    m_settings.position = {pos.x, pos.y};

    // 2D rotation is around z
    const b2Rot rot = b2MakeRot(m_transform->getRotation());
    m_settings.rotation = {rot.c, rot.s};
}

void RigidBody2D::rebuildBody(bool syncFromTransform) {
    if (!m_world) return;

    destroyBody();
    if (syncFromTransform) syncSettingsFromTransform();

    b2BodyDef bodyDef = Settings::ToB2d(m_settings);
    bodyDef.userData = this;
    m_box2dBodyId = b2CreateBody(m_world->getNativeWorldId(), &bodyDef);

    rebuildShape();
}

void RigidBody2D::rebuildShape() {
    if (!hasNativeBody()) return;

    destroyShape();
    if (!m_collisionShape) return;


    b2ShapeDef shapeDef = toB2dShapeDef(m_collisionSettings);
    shapeDef.material = PhysicsMaterial::ToB2d(m_material);
    m_nativeShapeId = b2CreatePolygonShape(
        m_box2dBodyId, &shapeDef, &m_collisionShape->getNativePolygon());
}

void RigidBody2D::destroyBody() {
    destroyShape();
    if (b2Body_IsValid(m_box2dBodyId)) {
        b2DestroyBody(m_box2dBodyId);
    }
    m_box2dBodyId = b2_nullBodyId;
}

void RigidBody2D::destroyShape() {
    if (b2Shape_IsValid(m_nativeShapeId)) {
        b2DestroyShape(m_nativeShapeId, true);
    }
    m_nativeShapeId = b2_nullShapeId;
}

void RigidBody2D::changeBodyType(BodyType type) {
    Settings settings = m_settings;
    settings.type = type;
    changeSettings(settings);
}

RigidBody2D::BodyType RigidBody2D::getBodyType() const {
    return m_settings.type;
}

void RigidBody2D::clearCollisionShape() {
    destroyShape();
    if (m_collisionShape) m_collisionShape->m_rigidBody = nullptr;
    m_collisionShape.reset();
}

void RigidBody2D::setPhysicsMaterial(const PhysicsMaterial &mat) {
    m_material = mat;
    if (b2Shape_IsValid(m_nativeShapeId)) {
        const auto b2Mat = PhysicsMaterial::ToB2d(mat);
        b2Shape_SetSurfaceMaterial(m_nativeShapeId, &b2Mat);
    }
}

const PhysicsMaterial & RigidBody2D::getPhysicsMaterial() const {
    return m_material;
}

void RigidBody2D::changeCollisionSettings(const CollisionSettings& settings) {
    if (m_collisionSettings == settings) return;
    const CollisionSettings previous = m_collisionSettings;
    m_collisionSettings = settings;
    applyCollisionSettings(previous, m_collisionSettings);
}

const RigidBody2D::CollisionSettings& RigidBody2D::getCollisionSettings() const {
    return m_collisionSettings;
}

const RigidBody2D::Settings & RigidBody2D::getSettings() const {
    return m_settings;
}

void RigidBody2D::changeSettings(const Settings &settings) {
    if (m_settings == settings) return;

    const Settings previous = m_settings;
    m_settings = settings;

    // No body yet, the stored settings get used on creation
    if (!hasNativeBody()) return;

    if (Settings::RequiresRecreation(previous, m_settings)) {
        // TODO: Not sure if position will be updated, may need to get from transform instead
        if (previous.position == m_settings.position && previous.rotation == m_settings.rotation) {
            const b2Pos pos = b2Body_GetPosition(m_box2dBodyId);
            const b2Rot rot = b2Body_GetRotation(m_box2dBodyId);
            m_settings.position = {pos.x, pos.y};
            m_settings.rotation = {rot.c, rot.s};
        }
        if (previous.linearVelocity == m_settings.linearVelocity) {
            const b2Vec2 v = b2Body_GetLinearVelocity(m_box2dBodyId);
            m_settings.linearVelocity = {v.x, v.y};
        }
        if (previous.angularVelocity == m_settings.angularVelocity)
            m_settings.angularVelocity = b2Body_GetAngularVelocity(m_box2dBodyId);

        rebuildBody(false);
        return;
    }

    const b2BodyId id = m_box2dBodyId;

    if (previous.type != m_settings.type)
        b2Body_SetType(id, BodyTypeToBox2D(m_settings.type));

    if (previous.position != m_settings.position || previous.rotation != m_settings.rotation) {
        b2Body_SetTransform(id,
            b2Pos{m_settings.position.x, m_settings.position.y},
            b2Rot{m_settings.rotation.x, m_settings.rotation.y});
    }

    if (previous.linearVelocity != m_settings.linearVelocity)
        b2Body_SetLinearVelocity(id, b2Vec2{m_settings.linearVelocity.x, m_settings.linearVelocity.y});

    if (previous.angularVelocity != m_settings.angularVelocity)
        b2Body_SetAngularVelocity(id, m_settings.angularVelocity);

    if (previous.linearDamping != m_settings.linearDamping)
        b2Body_SetLinearDamping(id, m_settings.linearDamping);

    if (previous.angularDamping != m_settings.angularDamping)
        b2Body_SetAngularDamping(id, m_settings.angularDamping);

    if (previous.gravityScale != m_settings.gravityScale)
        b2Body_SetGravityScale(id, m_settings.gravityScale);

    if (previous.sleepThreshold != m_settings.sleepThreshold)
        b2Body_SetSleepThreshold(id, m_settings.sleepThreshold);

    if (previous.safetyFactor != m_settings.safetyFactor)
        b2Body_SetSafetyFactor(id, m_settings.safetyFactor);

    if (previous.userData != m_settings.userData)
        b2Body_SetUserData(id, m_settings.userData);

    if (previous.motionLocks != m_settings.motionLocks)
        b2Body_SetMotionLocks(id, MotionLocks::ToB2d(m_settings.motionLocks));

    if (previous.enableSleep != m_settings.enableSleep)
        b2Body_EnableSleeping(id, m_settings.enableSleep);

    if (previous.isBullet != m_settings.isBullet)
        b2Body_SetBullet(id, m_settings.isBullet);

    if (previous.enableContactRecycling != m_settings.enableContactRecycling)
        b2Body_EnableContactRecycling(id, m_settings.enableContactRecycling);

    // Last, since setting velocities/transform can wake the body
    if (previous.isAwake != m_settings.isAwake)
        b2Body_SetAwake(id, m_settings.isAwake);
}

void RigidBody2D::applyCollisionSettings(const CollisionSettings& previous,
                                         const CollisionSettings& current) {
    if (!b2Shape_IsValid(m_nativeShapeId)) {
        if (hasNativeBody()) rebuildShape();
        return;
    }

    if (CollisionSettings::RequiresRecreation(previous, current)) {
        destroyShape();
        if (hasNativeBody()) rebuildShape();
        return;
    }

    const b2ShapeId id = m_nativeShapeId;

    if (previous.density != current.density)
        b2Shape_SetDensity(id, current.density, current.updateBodyMass);

    if (previous.collisionFilter != current.collisionFilter)
        b2Shape_SetFilter(id, toB2dShapeDef(current).filter);

    if (previous.enableSensorEvents != current.enableSensorEvents)
        b2Shape_EnableSensorEvents(id, current.enableSensorEvents);

    if (previous.enableContactEvents != current.enableContactEvents)
        b2Shape_EnableContactEvents(id, current.enableContactEvents);

    if (previous.enableHitEvents != current.enableHitEvents)
        b2Shape_EnableHitEvents(id, current.enableHitEvents);

    if (previous.enablePreSolveEvents != current.enablePreSolveEvents)
        b2Shape_EnablePreSolveEvents(id, current.enablePreSolveEvents);

    if (previous.userData != current.userData)
        b2Shape_SetUserData(id, current.userData);

    // updateBodyMass is only an argument to creation/SetDensity, nothing to apply on its own
}

void RigidBody2D::onCollisionShapeGeometryChanged(CollisionShape2D* shape, const b2Polygon& polygon) {
    if (shape == m_collisionShape.get() && b2Shape_IsValid(m_nativeShapeId)) {
        b2Shape_SetPolygon(m_nativeShapeId, &polygon);
    }
}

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
    // Box2d conversion functions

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

    b2SurfaceMaterial toB2dMaterial(const PhysicsMaterial& material) {
        b2SurfaceMaterial result = b2DefaultSurfaceMaterial();
        result.friction = material.friction;
        result.restitution = material.restitution;
        result.rollingResistance = material.rollingResistance;
        result.tangentSpeed = material.tangentSpeed;
        result.userMaterialId = material.userMaterialId;
        result.customColor = material.customColor;
        return result;
    }

    b2BodyType toB2dBodyType(RigidBody2D::BodyType type) {
        switch (type) {
            case RigidBody2D::BodyType::Static: return b2_staticBody;
            case RigidBody2D::BodyType::Dynamic: return b2_dynamicBody;
            case RigidBody2D::BodyType::Kinematic: return b2_kinematicBody;
        }
        throw std::invalid_argument("AGP_ENGINE::RIGIDBODY: Unsupported body type.");
    }

    b2MotionLocks toB2dMotionLocks(const RigidBody2D::MotionLocks& locks) {
        return b2MotionLocks{
            .linearX = locks.linearX,
            .linearY = locks.linearY,
            .angularZ = locks.angularZ
        };
    }

    b2BodyDef toB2dBodyDef(const RigidBody2D::Settings& settings) {
        auto bodyDef = b2DefaultBodyDef();
        bodyDef.type = toB2dBodyType(settings.type);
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
        bodyDef.motionLocks = toB2dMotionLocks(settings.motionLocks);
        bodyDef.enableSleep = settings.enableSleep;
        bodyDef.isAwake = settings.isAwake;
        bodyDef.isBullet = settings.isBullet;
        bodyDef.allowFastRotation = settings.allowFastRotation;
        bodyDef.enableContactRecycling = settings.enableContactRecycling;
        return bodyDef;
    }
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

struct RigidBody2D::Impl {
    Impl(RigidBody2D& owner, const Settings& settings) : owner(owner), settings(settings) {}
    ~Impl() { destroyBody(); }

    void begin(const Level& level);
    void setEnabled(bool enabled);
    void updateBody();
    void setCollisionShape(std::unique_ptr<CollisionShape2D> shape);
    void clearCollisionShape();
    void setPhysicsMaterial(const PhysicsMaterial& material);
    void changeCollisionSettings(const CollisionSettings& newSettings);
    void changeSettings(const Settings& newSettings);
    void setLinearVelocity(float x, float y);
    void onCollisionShapeGeometryChanged(CollisionShape2D* shape);
    void syncSettingsFromTransform();
    void rebuildBody(bool syncFromTransform = true);
    void rebuildShape();
    void destroyBody();
    void destroyShape();
    void applyCollisionSettings(const CollisionSettings& previous, const CollisionSettings& current);

    [[nodiscard]] bool hasNativeBody() const;

    RigidBody2D& owner;
    PhysicsWorld2D* world{};
    Transform2D* transform{};
    Settings settings{};
    CollisionSettings collisionSettings{};
    PhysicsMaterial material{};
    b2BodyId box2dBodyId{};
    b2ShapeId nativeShapeId{};
    std::unique_ptr<CollisionShape2D> collisionShape{};
};

void RigidBody2D::Impl::begin(const Level& level) {
    world = &level.getPhysicsWorld();
    rebuildBody();
}

void RigidBody2D::Impl::setEnabled(bool enabled) {
    if (!hasNativeBody()) return;
    if (enabled) b2Body_Enable(box2dBodyId);
    else b2Body_Disable(box2dBodyId);
}

void RigidBody2D::Impl::updateBody() {
    if (!transform || !hasNativeBody()) return;

    const auto position = b2Body_GetPosition(box2dBodyId);
    const auto rotation = b2Body_GetRotation(box2dBodyId);
    transform->setPosition({position.x, position.y});
    transform->setRotation(b2Rot_GetAngle(rotation));
}

bool RigidBody2D::Impl::hasNativeBody() const {
    return b2Body_IsValid(box2dBodyId);
}

void RigidBody2D::Impl::setLinearVelocity(float x, float y) {
    if (!hasNativeBody()) return;
    Settings updatedSettings = settings;
    updatedSettings.linearVelocity = {x, y};
    changeSettings(updatedSettings);
}

void RigidBody2D::Impl::syncSettingsFromTransform() {
    if (!transform) return;

    const auto& pos = transform->getPosition();
    settings.position = {pos.x, pos.y};

    const b2Rot rot = b2MakeRot(transform->getRotation());
    settings.rotation = {rot.c, rot.s};
}

void RigidBody2D::Impl::rebuildBody(bool syncFromTransform) {
    if (!world) return;

    destroyBody();
    if (syncFromTransform) syncSettingsFromTransform();

    b2BodyDef bodyDef = toB2dBodyDef(settings);
    bodyDef.userData = &owner;
    box2dBodyId = b2CreateBody(world->getNativeWorldId(), &bodyDef);

    rebuildShape();
}

void RigidBody2D::Impl::rebuildShape() {
    if (!hasNativeBody()) return;

    destroyShape();
    if (!collisionShape) return;

    b2ShapeDef shapeDef = toB2dShapeDef(collisionSettings);
    shapeDef.material = toB2dMaterial(material);
    nativeShapeId = b2CreatePolygonShape(
        box2dBodyId, &shapeDef, &collisionShape->getNativePolygon());
}

void RigidBody2D::Impl::destroyBody() {
    destroyShape();
    if (b2Body_IsValid(box2dBodyId)) {
        b2DestroyBody(box2dBodyId);
    }
    box2dBodyId = b2_nullBodyId;
}

void RigidBody2D::Impl::destroyShape() {
    if (b2Shape_IsValid(nativeShapeId)) {
        b2DestroyShape(nativeShapeId, true);
    }
    nativeShapeId = b2_nullShapeId;
}

void RigidBody2D::Impl::setCollisionShape(std::unique_ptr<CollisionShape2D> shape) {
    destroyShape();
    if (collisionShape) collisionShape->setBody(nullptr);
    collisionShape = std::move(shape);
    if (collisionShape) {
        collisionShape->setBody(&owner);
        if (hasNativeBody()) rebuildShape();
    }
}

void RigidBody2D::Impl::clearCollisionShape() {
    destroyShape();
    if (collisionShape) collisionShape->setBody(nullptr);
    collisionShape.reset();
}

void RigidBody2D::Impl::setPhysicsMaterial(const PhysicsMaterial& newMaterial) {
    material = newMaterial;
    if (b2Shape_IsValid(nativeShapeId)) {
        const auto b2Material = toB2dMaterial(material);
        b2Shape_SetSurfaceMaterial(nativeShapeId, &b2Material);
    }
}

void RigidBody2D::Impl::changeCollisionSettings(const CollisionSettings& newSettings) {
    if (collisionSettings == newSettings) return;
    const CollisionSettings previous = collisionSettings;
    collisionSettings = newSettings;
    applyCollisionSettings(previous, collisionSettings);
}

void RigidBody2D::Impl::changeSettings(const Settings& newSettings) {
    if (settings == newSettings) return;

    const Settings previous = settings;
    settings = newSettings;
    if (!hasNativeBody()) return;

    if (Settings::RequiresRecreation(previous, settings)) {
        if (previous.position == settings.position && previous.rotation == settings.rotation) {
            const b2Pos pos = b2Body_GetPosition(box2dBodyId);
            const b2Rot rot = b2Body_GetRotation(box2dBodyId);
            settings.position = {pos.x, pos.y};
            settings.rotation = {rot.c, rot.s};
        }
        if (previous.linearVelocity == settings.linearVelocity) {
            const b2Vec2 velocity = b2Body_GetLinearVelocity(box2dBodyId);
            settings.linearVelocity = {velocity.x, velocity.y};
        }
        if (previous.angularVelocity == settings.angularVelocity)
            settings.angularVelocity = b2Body_GetAngularVelocity(box2dBodyId);

        rebuildBody(false);
        return;
    }

    const b2BodyId id = box2dBodyId;
    if (previous.type != settings.type)
        b2Body_SetType(id, toB2dBodyType(settings.type));

    if (previous.position != settings.position || previous.rotation != settings.rotation) {
        b2Body_SetTransform(id,
            b2Pos{settings.position.x, settings.position.y},
            b2Rot{settings.rotation.x, settings.rotation.y});
    }

    if (previous.linearVelocity != settings.linearVelocity)
        b2Body_SetLinearVelocity(id, b2Vec2{settings.linearVelocity.x, settings.linearVelocity.y});
    if (previous.angularVelocity != settings.angularVelocity)
        b2Body_SetAngularVelocity(id, settings.angularVelocity);
    if (previous.linearDamping != settings.linearDamping)
        b2Body_SetLinearDamping(id, settings.linearDamping);
    if (previous.angularDamping != settings.angularDamping)
        b2Body_SetAngularDamping(id, settings.angularDamping);
    if (previous.gravityScale != settings.gravityScale)
        b2Body_SetGravityScale(id, settings.gravityScale);
    if (previous.sleepThreshold != settings.sleepThreshold)
        b2Body_SetSleepThreshold(id, settings.sleepThreshold);
    if (previous.safetyFactor != settings.safetyFactor)
        b2Body_SetSafetyFactor(id, settings.safetyFactor);
    if (previous.userData != settings.userData)
        b2Body_SetUserData(id, settings.userData);
    if (previous.motionLocks != settings.motionLocks)
        b2Body_SetMotionLocks(id, toB2dMotionLocks(settings.motionLocks));
    if (previous.enableSleep != settings.enableSleep)
        b2Body_EnableSleeping(id, settings.enableSleep);
    if (previous.isBullet != settings.isBullet)
        b2Body_SetBullet(id, settings.isBullet);
    if (previous.enableContactRecycling != settings.enableContactRecycling)
        b2Body_EnableContactRecycling(id, settings.enableContactRecycling);

    if (previous.isAwake != settings.isAwake)
        b2Body_SetAwake(id, settings.isAwake);
}

void RigidBody2D::Impl::applyCollisionSettings(
    const CollisionSettings& previous, const CollisionSettings& current) {
    if (!b2Shape_IsValid(nativeShapeId)) {
        if (hasNativeBody()) rebuildShape();
        return;
    }

    if (CollisionSettings::RequiresRecreation(previous, current)) {
        destroyShape();
        if (hasNativeBody()) rebuildShape();
        return;
    }

    if (previous.density != current.density)
        b2Shape_SetDensity(nativeShapeId, current.density, current.updateBodyMass);
    if (previous.collisionFilter != current.collisionFilter)
        b2Shape_SetFilter(nativeShapeId, toB2dShapeDef(current).filter);
    if (previous.enableSensorEvents != current.enableSensorEvents)
        b2Shape_EnableSensorEvents(nativeShapeId, current.enableSensorEvents);
    if (previous.enableContactEvents != current.enableContactEvents)
        b2Shape_EnableContactEvents(nativeShapeId, current.enableContactEvents);
    if (previous.enableHitEvents != current.enableHitEvents)
        b2Shape_EnableHitEvents(nativeShapeId, current.enableHitEvents);
    if (previous.enablePreSolveEvents != current.enablePreSolveEvents)
        b2Shape_EnablePreSolveEvents(nativeShapeId, current.enablePreSolveEvents);
    if (previous.userData != current.userData)
        b2Shape_SetUserData(nativeShapeId, current.userData);
}

void RigidBody2D::Impl::onCollisionShapeGeometryChanged(CollisionShape2D* shape) {
    if (shape == collisionShape.get() && b2Shape_IsValid(nativeShapeId)) {
        b2Shape_SetPolygon(nativeShapeId, &shape->getNativePolygon());
    }
}

RigidBody2D::RigidBody2D() : m_impl(std::make_unique<Impl>(*this, Settings{})) {}

RigidBody2D::RigidBody2D(const Settings& settings)
    : m_impl(std::make_unique<Impl>(*this, settings)) {}

RigidBody2D::~RigidBody2D() = default;

void RigidBody2D::onAttach(Entity* entity) {
    Component::onAttach(entity);
    m_impl->transform = entity->transform;
}

void RigidBody2D::onBegin(const Level& level) {
    Component::onBegin(level);
    if (!m_impl->transform && m_owner) m_impl->transform = m_owner->transform;
    m_impl->begin(level);
}

void RigidBody2D::fixedUpdate(float fixedTime) {
    Component::fixedUpdate(fixedTime);
}

void RigidBody2D::onDestroy() {
    Component::onDestroy();
    m_impl->destroyBody();
}

void RigidBody2D::onEnable() {
    Component::onEnable();
    m_impl->setEnabled(true);
}

void RigidBody2D::onDisable() {
    Component::onDisable();
    m_impl->setEnabled(false);
}

void RigidBody2D::updateBody() {
    m_impl->updateBody();
}

void RigidBody2D::changeBodyType(BodyType type) {
    Settings settings = m_impl->settings;
    settings.type = type;
    m_impl->changeSettings(settings);
}

RigidBody2D::BodyType RigidBody2D::getBodyType() const {
    return m_impl->settings.type;
}

void RigidBody2D::setCollisionShapeImpl(std::unique_ptr<CollisionShape2D> shape) {
    m_impl->setCollisionShape(std::move(shape));
}

void RigidBody2D::clearCollisionShape() {
    m_impl->clearCollisionShape();
}

CollisionShape2D* RigidBody2D::getCollisionShape() const {
    return m_impl->collisionShape.get();
}

void RigidBody2D::setPhysicsMaterial(const PhysicsMaterial& material) {
    m_impl->setPhysicsMaterial(material);
}

const PhysicsMaterial& RigidBody2D::getPhysicsMaterial() const {
    return m_impl->material;
}

void RigidBody2D::changeCollisionSettings(const CollisionSettings& settings) {
    m_impl->changeCollisionSettings(settings);
}

const RigidBody2D::CollisionSettings& RigidBody2D::getCollisionSettings() const {
    return m_impl->collisionSettings;
}

void RigidBody2D::changeSettings(const Settings& settings) {
    m_impl->changeSettings(settings);
}

const RigidBody2D::Settings& RigidBody2D::getSettings() const {
    return m_impl->settings;
}

bool RigidBody2D::hasNativeBody() const {
    return m_impl->hasNativeBody();
}

b2BodyId RigidBody2D::getNativeBodyId() const {
    return m_impl->box2dBodyId;
}

b2ShapeId RigidBody2D::getNativeShapeId() const {
    return m_impl->nativeShapeId;
}

void RigidBody2D::setLinearVelocity(float x, float y) {
    m_impl->setLinearVelocity(x, y);
}

void RigidBody2D::onCollisionShapeGeometryChanged(CollisionShape2D* shape) {
    m_impl->onCollisionShapeGeometryChanged(shape);
}

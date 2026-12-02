//
// Created by seer on 01/12/26.
//

#include "../../include/AGP_Engine/Physics/PhysicsWorld2D.h"

#include "Core/Level.h"
#include "Core/ECS/Components/RigidBody2D.h"
#include "Core/ECS/Entity.h"


AGPEngine::PhysicsWorld2D::~PhysicsWorld2D() {
    b2DestroyWorld(m_box2DWorldID);
    m_box2DWorldID = {};
}

void AGPEngine::PhysicsWorld2D::fixedUpdate(const Level &level, float fixedTime) const {
    // Default to 4 substeps
    b2World_Step(m_box2DWorldID, fixedTime, 4);

    processSensorEvents();
    processContactEvents();

    for (const auto& entity : level.getEntities()) {

        if (auto* rigidBody = entity->getComponent<RigidBody2D>()) {
            rigidBody->fixedUpdate(fixedTime);
        }
    }
}

b2WorldId AGPEngine::PhysicsWorld2D::getNativeWorldId() const {
    return m_box2DWorldID;
}

void AGPEngine::PhysicsWorld2D::processSensorEvents() const {

    // Get sensor events
    b2SensorEvents sensorEvents = b2World_GetSensorEvents(m_box2DWorldID);

    // Process begin touch events
    for (int i = 0; i < sensorEvents.beginCount; ++i) {
        const b2SensorBeginTouchEvent& beginTouch = sensorEvents.beginEvents[i];

        if (!b2Shape_IsValid(beginTouch.sensorShapeId)) continue;

        b2BodyId sensorBodyId  = b2Shape_GetBody(beginTouch.sensorShapeId);
        auto* sensorBody = static_cast<RigidBody2D*>(b2Body_GetUserData(sensorBodyId));
        // Sensor shape exists but visitor may not
        if (!b2Shape_IsValid(beginTouch.visitorShapeId)) {
            sensorBody->getOwner()->sensorTouchBegin(nullptr);
            continue;
        }

        b2BodyId visitorBodyId = b2Shape_GetBody(beginTouch.visitorShapeId);
        auto* visitorBody = static_cast<RigidBody2D*>(b2Body_GetUserData(visitorBodyId));
        sensorBody->getOwner()->sensorTouchBegin(visitorBody);
    }

    // Process end touch events
    for (int i = 0; i < sensorEvents.endCount; ++i) {
        const b2SensorEndTouchEvent& endTouch = sensorEvents.endEvents[i];

        if (!b2Shape_IsValid(endTouch.sensorShapeId)) continue;

        b2BodyId sensorBodyId  = b2Shape_GetBody(endTouch.sensorShapeId);
        auto* sensorBody = static_cast<RigidBody2D*>(b2Body_GetUserData(sensorBodyId));
        if (!sensorBody) continue;
        // Sensor shape exists but visitor may not
        if (!b2Shape_IsValid(endTouch.visitorShapeId)) {
            sensorBody->getOwner()->sensorTouchEnd(nullptr);
            continue;
        }

        b2BodyId visitorBodyId = b2Shape_GetBody(endTouch.visitorShapeId);
        auto* visitorBody = static_cast<RigidBody2D*>(b2Body_GetUserData(visitorBodyId));
        sensorBody->getOwner()->sensorTouchEnd(visitorBody);
    }
}

void AGPEngine::PhysicsWorld2D::processContactEvents() const {

    b2ContactEvents contactEvents = b2World_GetContactEvents(m_box2DWorldID);

    for (int i = 0; i < contactEvents.beginCount; ++i) {
        const b2ContactBeginTouchEvent& beginEvent = contactEvents.beginEvents[i];

        // TODO: Add contact data/manifold
        b2ShapeId shapeA = beginEvent.shapeIdA;
        b2ShapeId shapeB = beginEvent.shapeIdB;

        if (b2Shape_IsValid(shapeA)) {
            b2BodyId bodyA = b2Shape_GetBody(shapeA);
            auto* contactBodyA = static_cast<RigidBody2D*>(b2Body_GetUserData(bodyA));
            if (!contactBodyA) continue;
            if (!b2Shape_IsValid(shapeB)) {
                contactBodyA->getOwner()->contactBegin(nullptr);
                continue;
            }
            auto* contactBodyB = static_cast<RigidBody2D*>(b2Body_GetUserData(b2Shape_GetBody(shapeB)));
            contactBodyA->getOwner()->contactBegin(contactBodyB);
        }

        if (b2Shape_IsValid(shapeB)) {
            b2BodyId bodyB = b2Shape_GetBody(shapeB);
            auto* contactBodyB = static_cast<RigidBody2D*>(b2Body_GetUserData(bodyB));
            if (!contactBodyB) continue;
            if (!b2Shape_IsValid(shapeA)) {
               contactBodyB->getOwner()->contactBegin(nullptr);
                continue;
            }
            auto* contactBodyA = static_cast<RigidBody2D*>(b2Body_GetUserData(b2Shape_GetBody(shapeB)));
            contactBodyB->getOwner()->contactBegin(contactBodyA);
        }
    }

    // Contact end events
    for (int i = 0; i < contactEvents.endCount; ++i) {
        const b2ContactEndTouchEvent& endEvent = contactEvents.endEvents[i];

        // TODO: Add contact data/manifold
        b2ShapeId shapeA = endEvent.shapeIdA;
        b2ShapeId shapeB = endEvent.shapeIdB;

        if (b2Shape_IsValid(shapeA)) {
            b2BodyId bodyA = b2Shape_GetBody(shapeA);
            auto* contactBodyA = static_cast<RigidBody2D*>(b2Body_GetUserData(bodyA));
            if (!contactBodyA) continue;
            if (!b2Shape_IsValid(shapeB)) {
                contactBodyA->getOwner()->contactEnd(nullptr);
                continue;
            }
            auto* contactBodyB = static_cast<RigidBody2D*>(b2Body_GetUserData(b2Shape_GetBody(shapeB)));
            contactBodyA->getOwner()->contactEnd(contactBodyB);
        }

        if (b2Shape_IsValid(shapeB)) {
            b2BodyId bodyB = b2Shape_GetBody(shapeB);
            auto* contactBodyB = static_cast<RigidBody2D*>(b2Body_GetUserData(bodyB));
            if (!contactBodyB) continue;
            if (!b2Shape_IsValid(shapeA)) {
                contactBodyB->getOwner()->contactEnd(nullptr);
                continue;
            }
            auto* contactBodyA = static_cast<RigidBody2D*>(b2Body_GetUserData(b2Shape_GetBody(shapeB)));
            contactBodyB->getOwner()->contactEnd(contactBodyA);
        }
    }

    // Contact hit events
    for (int i = 0; i < contactEvents.hitCount; ++i) {
        const b2ContactHitEvent& hit = contactEvents.hitEvents[i];

        b2ShapeId shapeA = hit.shapeIdA;
        b2ShapeId shapeB = hit.shapeIdB;

        if (b2Shape_IsValid(shapeA)) {
            b2BodyId bodyA = b2Shape_GetBody(shapeA);
            auto* contactBodyA = static_cast<RigidBody2D*>(b2Body_GetUserData(bodyA));
            if (!contactBodyA) continue;
            if (!b2Shape_IsValid(shapeB)) {
                contactBodyA->getOwner()->contactBegin(nullptr);
                continue;
            }
            auto* contactBodyB = static_cast<RigidBody2D*>(b2Body_GetUserData(b2Shape_GetBody(shapeB)));
            contactBodyA->getOwner()->contactBegin(contactBodyB);
        }

        if (b2Shape_IsValid(shapeB)) {
            b2BodyId bodyB = b2Shape_GetBody(shapeB);
            auto* contactBodyB = static_cast<RigidBody2D*>(b2Body_GetUserData(bodyB));
            if (!contactBodyB) continue;
            if (!b2Shape_IsValid(shapeA)) {
               contactBodyB->getOwner()->contactBegin(nullptr);
                continue;
            }
            auto* contactBodyA = static_cast<RigidBody2D*>(b2Body_GetUserData(b2Shape_GetBody(shapeB)));
            contactBodyB->getOwner()->contactBegin(contactBodyA);
        }
    }

}

PhysicsWorldDesc PhysicsWorldDesc::GetDefaultDesc() {
    return b2dToPhysicsWorldDesc(b2DefaultWorldDef());
}

PhysicsWorldDesc PhysicsWorldDesc::b2dToPhysicsWorldDesc(const b2WorldDef &def) {
    PhysicsWorldDesc out{};

    out.gravity                  = glm::vec2(def.gravity.x, def.gravity.y);

    out.restitutionThreshold     = def.restitutionThreshold;
    out.restitutionIterations    = def.restitutionIterations;
    out.enableRestitutionPropagation = def.enableRestitutionPropagation;
    out.hitEventThreshold        = def.hitEventThreshold;

    out.contactHertz             = def.contactHertz;
    out.contactDampingRatio      = def.contactDampingRatio;
    out.contactSpeed             = def.contactSpeed;
    out.maximumLinearSpeed       = def.maximumLinearSpeed;

    out.enableSleep              = def.enableSleep;
    out.enableContinuous         = def.enableContinuous;

    out.workerCount              = def.workerCount;
    out.userData                 = def.userData;

    return out;
}

b2WorldDef PhysicsWorldDesc::physicsWorldDescTob2dDef(const PhysicsWorldDesc &desc) {
    b2WorldDef def = b2DefaultWorldDef();      // start from Box2D defaults

    def.gravity                  = { desc.gravity.x, desc.gravity.y };

    def.restitutionThreshold     = desc.restitutionThreshold;
    def.restitutionIterations    = desc.restitutionIterations;
    def.enableRestitutionPropagation = desc.enableRestitutionPropagation;
    def.hitEventThreshold        = desc.hitEventThreshold;

    def.contactHertz             = desc.contactHertz;
    def.contactDampingRatio      = desc.contactDampingRatio;
    def.contactSpeed             = desc.contactSpeed;
    def.maximumLinearSpeed       = desc.maximumLinearSpeed;

    def.enableSleep              = desc.enableSleep;
    def.enableContinuous         = desc.enableContinuous;

    def.workerCount              = desc.workerCount;
    def.userData                 = desc.userData;

    // internalValue and capacity are left as b2DefaultWorldDef() set them.
    return def;
}

AGPEngine::PhysicsWorld2D::PhysicsWorld2D(const PhysicsWorldDesc &desc) {
    auto worldDef = PhysicsWorldDesc::physicsWorldDescTob2dDef(desc);
    m_box2DWorldID = b2CreateWorld(&worldDef);
}

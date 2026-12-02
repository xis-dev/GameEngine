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

    for (const auto& entity : level.getEntities()) {

        if (auto* rigidBody = entity->getComponent<RigidBody2D>()) {
            rigidBody->fixedUpdate(fixedTime);
        }
    }
}

b2WorldId AGPEngine::PhysicsWorld2D::getNativeWorldId() const {
    return m_box2DWorldID;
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

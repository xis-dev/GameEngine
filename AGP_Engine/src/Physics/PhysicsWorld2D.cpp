//
// Created by seer on 01/12/26.
//

#include "../../include/AGP_Engine/Physics/PhysicsWorld2D.h"

AGPEngine::PhysicsWorld2D::PhysicsWorld2D() {
    b2WorldDef worldDef = b2DefaultWorldDef();
    worldDef.gravity = b2Vec2{0.0f, -10.0f};
    worldDef.workerCount = 4;

    m_box2DWorldID = b2CreateWorld(&worldDef);
}

AGPEngine::PhysicsWorld2D::~PhysicsWorld2D() {
    b2DestroyWorld(m_box2DWorldID);
    m_box2DWorldID = {};
}

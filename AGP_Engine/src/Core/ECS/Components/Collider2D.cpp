//
// Created by seer on 02/12/26.
//

#include "../../../../include/AGP_Engine/Core/ECS/Components/Collider2D.h"

using namespace AGPEngine;
b2Filter Collider2D::Filter::ToB2d(const Filter &filter) {
    return b2Filter {
        .categoryBits = filter.categoryBits,
        .maskBits = filter.maskBits,
        .groupIndex = filter.groupIndex
    };
}

Collider2D::Filter Collider2D::Filter::FromB2d(const b2Filter &filter) {
    return Filter {
        .categoryBits = filter.categoryBits,
        .maskBits = filter.maskBits,
        .groupIndex = filter.groupIndex
    };
}

Collider2D::Settings Collider2D::Settings::FromB2d(const b2ShapeDef &def) {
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

b2ShapeDef Collider2D::Settings::ToB2d(const Settings &settings) {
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

bool Collider2D::Settings::RequiresRecreation(const Settings &from, const Settings &to) {
    return from.isSensor != to.isSensor ||
           from.enableCustomFiltering != to.enableCustomFiltering ||
           from.invokeContactCreation != to.invokeContactCreation;
}

void Collider2D::changeSettings(const Settings &settings) {
    // Settings unchanged so leave as be
    if (m_settings == settings) return;

    const Settings previous = m_settings;
    m_settings = settings;
    OnSettingsChanged.broadcast(previous, m_settings);
}

const Collider2D::Settings & Collider2D::getSettings() const {
    return m_settings;
}

void Collider2D::onDestroy() {
    Component::onDestroy();
    OnColliderDestroyed.broadcast();
}

void Collider2D::notifyGeometryChanged() {
    OnGeometryChanged.broadcast(m_box2dPolygon);
}

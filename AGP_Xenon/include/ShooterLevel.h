#pragma once

#include "AGP_Engine/Core/Level.h"

class ShooterLevel: public AGPEngine::Level{

public:
    ShooterLevel() = default;
    void onGameBegin() override;
    void onUpdate(float deltaTime) override;
    AGPEngine::Entity* background{};
};

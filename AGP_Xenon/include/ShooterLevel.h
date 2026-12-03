#pragma once

#include "AGP_Engine/Core/Level.h"

class ShooterLevel: public AGPEngine::Level{

public:
    ShooterLevel() = default;
    void onGameBegin() override;
    AGPEngine::Entity* background{};
};

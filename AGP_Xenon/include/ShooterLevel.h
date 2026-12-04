#pragma once

#include "AGP_Engine/Core/Level.h"

class ShooterLevel: public AGPEngine::Level{

public:
    ShooterLevel() = default;
    void onGameBegin() override;

    void spawnLonerEnemy();

private:
    void resizeBackground(int, int);

    AGPEngine::Entity* m_backgroundEntity{};
    AGPEngine::ScopedBinding<int, int> m_viewportResizedBinding{};
};

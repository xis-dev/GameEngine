#pragma once

#include <memory>
#include  "AGP_Engine/Core/Game.h"

class ShooterGame: public AGPEngine::Game {
    public:
    [[nodiscard]] AGPEngine::EngineConfig config() const override;
    void setup(AGPEngine::Engine& engine) override;
    std::unique_ptr<AGPEngine::Level> createFirstLevel() override;
};
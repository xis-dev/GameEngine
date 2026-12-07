#pragma once
#include <memory>

#include "EngineConfig.h"

namespace AGPEngine {
    class Level;
    class Engine;

    class Game {
    public:
        virtual ~Game() = default;

        [[nodiscard]] virtual EngineConfig config() const {return {};}

        // Call once engine is running, before first level
        virtual void setup(Engine&) = 0;

        // The level the game loop starts with. The engine takes ownership
        virtual std::unique_ptr<Level> createFirstLevel() = 0;
    };

    std::unique_ptr<Game> createGame();
}



#include "Core/Engine.h"
#include "Core/Game.h"

using namespace AGPEngine;
int main() {
    try {

        std::unique_ptr<Game> game = createGame();

        Engine engine {game->config()};
        if (!engine.isValid()) {
            std::cerr << "AGP_Engine: Failed to create engine" << std::endl;
            return -1;
        }

        game->setup(engine);

        engine.run(game->createFirstLevel());
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error:" << e.what() << std::endl;
    }
    return 0;
}

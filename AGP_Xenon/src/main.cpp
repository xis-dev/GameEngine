#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Resources/ResourceLoadDescriptor.h"
#include "include/ShooterLevel.h"

void AGPEngine::createGame() {
    Engine engine{512, 512, "AGPEngine", false};
    auto* textureManager = Engine::GetTextureManager();

    textureManager->load("Graphics/galaxy2.bmp", {{.name = "background"}});
    textureManager->load("Graphics/Ship1.bmp", {{.name = "playerIdle"}});
    textureManager->load("Graphics/Blocks.bmp", {{.name = "blocks"}});
    textureManager->load("Graphics/rusher.bmp", {{.name = "rusher"}});
    textureManager->load("Graphics/explode64.bmp", {{.name = "rusherDeath"}});

    ShooterLevel level{};
    engine.run(level);
}

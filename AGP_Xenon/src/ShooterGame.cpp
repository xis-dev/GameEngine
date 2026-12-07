#include "include/ShooterGame.h"

#include "include/ShooterLevel.h"
#include "include/Common.h"

std::unique_ptr<AGPEngine::Game> AGPEngine::createGame() {
    return std::make_unique<ShooterGame>();
}

AGPEngine::EngineConfig ShooterGame::config() const {
    return {
        .windowWidth = 512,
        .windowHeight = 512,
        .windowTitle = "Xenon Shooter",
    };
}

void ShooterGame::setup(AGPEngine::Engine& engine) {

    auto texMgr = engine.getTextureManager();
    const AGPEngine::ColorKey magenta{255, 0, 255, 0};
    // Lambda to easily load textures
    auto sprite = [&](const char* name, const char* file) {
        texMgr->load(std::string("assets/Graphics/") + file, AGPEngine::TextureLoadOptions{{.name = name}, magenta});
    };

    // The background scrolls, so it must wrap (and is therefore kept out of the atlas)
    AGPEngine::SamplerInfo wrap;
    wrap.xWrap = wrap.yWrap = AGPEngine::SamplerInfo::WrapType::MirroredRepeat;
    texMgr->load("assets/Graphics/galaxy2.bmp", AGPEngine::TextureLoadOptions{{.name = AGP_Xenon::Tex::Background}, {}, wrap});

    sprite(AGP_Xenon::Tex::Ship,         "Ship1.bmp");
    sprite(AGP_Xenon::Tex::PlayerBullet, "playerjet.bmp");
    sprite(AGP_Xenon::Tex::EnemyBullet,  "EnWeap6.bmp");
    sprite(AGP_Xenon::Tex::Drone,        "drone.bmp");
    sprite(AGP_Xenon::Tex::Rusher,       "rusher.bmp");
    sprite(AGP_Xenon::Tex::Loner,       "LonerA.bmp");
    sprite(AGP_Xenon::Tex::Explode16,    "explode16.bmp");
    sprite(AGP_Xenon::Tex::Explode32,    "explode32.bmp");
    sprite(AGP_Xenon::Tex::Explode64,    "explode64.bmp");
    sprite(AGP_Xenon::Tex::PUWeapon,     "PUWeapon.bmp");
    sprite(AGP_Xenon::Tex::PUShield,     "PUShield.bmp");
    sprite(AGP_Xenon::Tex::PUSpeed,      "PUSpeed.bmp");
    sprite(AGP_Xenon::Tex::PUScore,      "PUScore.bmp");
    sprite(AGP_Xenon::Tex::PUInvuln,     "PUInvuln.bmp");
    sprite(AGP_Xenon::Tex::PULife,       "PULife.bmp");
    sprite(AGP_Xenon::Tex::Font,         "Font8x8.bmp");

    ShooterLevel level{};
}

std::unique_ptr<AGPEngine::Level> ShooterGame::createFirstLevel() {
    return std::make_unique<ShooterLevel>();
}

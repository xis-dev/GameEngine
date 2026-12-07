#include "include/ShooterGame.h"

#include "include/ShooterLevel.h"
#include "include/XenonCommon.h"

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
    texMgr->load("assets/Graphics/galaxy2.bmp", AGPEngine::TextureLoadOptions{{.name = Xenon::Tex::Background}, {}, wrap});

    sprite(Xenon::Tex::Ship,         "Ship1.bmp");
    sprite(Xenon::Tex::PlayerBullet, "playerjet.bmp");
    sprite(Xenon::Tex::EnemyBullet,  "EnWeap6.bmp");
    sprite(Xenon::Tex::Drone,        "drone.bmp");
    sprite(Xenon::Tex::Rusher,       "rusher.bmp");
    sprite(Xenon::Tex::LonerA,       "LonerA.bmp");
    sprite(Xenon::Tex::LonerB,       "LonerB.bmp");
    sprite(Xenon::Tex::LonerC,       "LonerC.bmp");
    sprite(Xenon::Tex::Explode16,    "explode16.bmp");
    sprite(Xenon::Tex::Explode32,    "explode32.bmp");
    sprite(Xenon::Tex::Explode64,    "explode64.bmp");
    sprite(Xenon::Tex::PUWeapon,     "PUWeapon.bmp");
    sprite(Xenon::Tex::PUShield,     "PUShield.bmp");
    sprite(Xenon::Tex::PUSpeed,      "PUSpeed.bmp");
    sprite(Xenon::Tex::PUScore,      "PUScore.bmp");
    sprite(Xenon::Tex::PUInvuln,     "PUInvuln.bmp");
    sprite(Xenon::Tex::PULife,       "PULife.bmp");
    sprite(Xenon::Tex::Font,         "Font8x8.bmp");

    ShooterLevel level{};
}

std::unique_ptr<AGPEngine::Level> ShooterGame::createFirstLevel() {
    return std::make_unique<ShooterLevel>();
}

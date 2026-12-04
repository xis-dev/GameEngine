#include "AGP_Engine/Core/Engine.h"
#include "AGP_Engine/Resources/ResourceLoadDescriptor.h"
#include "include/ShooterLevel.h"
#include "include/XenonCommon.h"

void AGPEngine::createGame() {
    Engine engine{512, 512, "AGPEngine", false};
    auto* tm = Engine::GetTextureManager();

    // Xenon 2000 sprites use pure magenta as "transparent"
    const ColorKey magenta{255, 0, 255, 0};
    auto sprite = [&](const char* name, const char* file) {
        tm->load(std::string("Graphics/") + file, TextureLoadOptions{{.name = name}, magenta});
    };

    // The background scrolls, so it must wrap (and is therefore kept out of the atlas)
    SamplerInfo wrap;
    wrap.xWrap = wrap.yWrap = SamplerInfo::WrapType::MirroredRepeat;
    tm->load("Graphics/galaxy2.bmp", TextureLoadOptions{{.name = Xenon::Tex::Background}, {}, wrap});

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
    engine.run(level);
}
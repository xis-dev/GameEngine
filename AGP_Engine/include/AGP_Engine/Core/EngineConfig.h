#pragma once
#include <cstdint>

namespace AGPEngine {
    struct EngineConfig {
        uint32_t windowWidth {512};
        uint32_t windowHeight {512};
        std::string windowTitle {"AGPEngine Game"};
    };
}

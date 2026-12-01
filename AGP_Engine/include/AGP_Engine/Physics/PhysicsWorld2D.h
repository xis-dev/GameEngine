#pragma once

#include <expected>
#include <box2d/box2d.h>

#include "Utility/Utility.h"

namespace AGPEngine {
    class PhysicsWorld2D {

    public:
        PhysicsWorld2D();
        ~PhysicsWorld2D();
        static std::expected<PhysicsWorld2D, Error<PhysicsWorld2D>> Create();
    private:
        b2WorldId m_box2DWorldID{};
    };
}

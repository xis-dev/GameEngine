#pragma once

#include <expected>
#include <box2d/box2d.h>

#include "glm/vec2.hpp"
#include "Utility/Utility.h"


struct PhysicsWorldDesc
{
    PhysicsWorldDesc() {*this = GetDefaultDesc();}
    glm::vec2 gravity{ 0.0f, -10.0f };

    float restitutionThreshold        = 1.0f;   // m/s
    int   restitutionIterations       = 8;
    bool  enableRestitutionPropagation = false;
    float hitEventThreshold           = 1.0f;   // m/s

    float contactHertz                = 30.0f;
    float contactDampingRatio         = 10.0f;
    float contactSpeed                = 3.0f;   // m/s
    float maximumLinearSpeed          = 400.0f; // m/s

    bool  enableSleep                 = true;
    bool  enableContinuous            = true;

    int   workerCount                 = 1;
    void* userData                    = nullptr;

    static PhysicsWorldDesc GetDefaultDesc();
    static PhysicsWorldDesc b2dToPhysicsWorldDesc(const b2WorldDef& def);
    static b2WorldDef physicsWorldDescTob2dDef(const PhysicsWorldDesc& desc);
};

namespace AGPEngine {
    class PhysicsWorld2D {

        struct Units {
            static constexpr float PixelsPerMeter = 32.0f;
            static constexpr float toPixels(float meters) {return meters * PixelsPerMeter;}
            static constexpr float toMeters(float pixels) {return pixels / PixelsPerMeter;}
        };
    public:
        PhysicsWorld2D(const PhysicsWorldDesc& desc = {});
        ~PhysicsWorld2D();

        [[nodiscard]] b2WorldId getNativeWorldId() const;
    private:
        b2WorldId m_box2DWorldID{};
    };
}

#pragma once

#include <expected>
#include <utility>
#include <box2d/box2d.h>

#include "glm/vec2.hpp"


struct PhysicsWorldDesc
{
    PhysicsWorldDesc() = default;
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
    class Level;
    class PhysicsWorld2D {

    public:
        struct Units {
            static constexpr float PixelsPerMeter = 16.0f;
            static constexpr float toPixels(float meters) {return meters * PixelsPerMeter;}
            static constexpr float toMeters(float pixels) {return pixels / PixelsPerMeter;}
        };


    public:
        PhysicsWorld2D(const PhysicsWorldDesc& desc = {});
        PhysicsWorld2D(const PhysicsWorld2D&) = delete;
        PhysicsWorld2D& operator=(const PhysicsWorld2D&) = delete;

        PhysicsWorld2D(PhysicsWorld2D&& world) noexcept: m_box2DWorldID(
            std::exchange(world.m_box2DWorldID, b2_nullWorldId)) {}
        PhysicsWorld2D& operator=(PhysicsWorld2D&& world) noexcept {
            if (this != &world) {
                m_box2DWorldID = std::exchange(world.m_box2DWorldID, b2_nullWorldId);
            }
            return *this;
        }
        ~PhysicsWorld2D();


        void fixedUpdate(const Level& level, float fixedTime) const;

        [[nodiscard]] b2WorldId getNativeWorldId() const;
    private:
        b2WorldId m_box2DWorldID{};

        float accumulator{};
        static constexpr float TimeStep = 1.0f / 60.0f;
        static constexpr float MaxFrameTime = 0.25f;

        void processSensorEvents() const;
        void processContactEvents() const;
    };
}

#pragma once

#include <memory>

#include "glm/vec2.hpp"

struct b2WorldId;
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
        ~PhysicsWorld2D();

        PhysicsWorld2D(const PhysicsWorld2D&) = delete;
        PhysicsWorld2D& operator=(const PhysicsWorld2D&) = delete;

        PhysicsWorld2D(PhysicsWorld2D&& world) noexcept;
        PhysicsWorld2D& operator=(PhysicsWorld2D&& world) noexcept;

        void fixedUpdate(const Level& level, float fixedTime) const;

        [[nodiscard]] struct b2WorldId getNativeWorldId() const;

    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}

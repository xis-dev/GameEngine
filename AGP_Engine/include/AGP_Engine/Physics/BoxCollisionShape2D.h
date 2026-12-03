#pragma once

#include "CollisionShape2D.h"

namespace AGPEngine {
    class BoxCollisionShape2D final : public CollisionShape2D {
    public:
        BoxCollisionShape2D() : BoxCollisionShape2D(0.5f, 0.5f) {}
        BoxCollisionShape2D(float halfWidth, float halfHeight);

        void resize(float halfWidth, float halfHeight);

        [[nodiscard]] float getHalfWidth() const { return m_halfWidth; }
        [[nodiscard]] float getHalfHeight() const { return m_halfHeight; }

    private:
        float m_halfWidth{};
        float m_halfHeight{};
    };
}

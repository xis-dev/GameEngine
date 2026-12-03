#pragma once
#include "Collider2D.h"

namespace AGPEngine {
    class BoxCollider2D: public Collider2D {
    public:
        BoxCollider2D(): BoxCollider2D(0.5f, 0.5f) {}
        BoxCollider2D(float halfWidth, float halfHeight);

        void resize(float halfWidth, float halfHeight);

        [[nodiscard]] float getHalfWidth() const {return m_halfWidth;}
        [[nodiscard]] float getHalfHeight() const {return m_halfHeight;}
    protected:
        float m_halfWidth{};
        float m_halfHeight{};
    };
}

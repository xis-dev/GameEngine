#pragma once

#include <memory>

struct b2Polygon;
namespace AGPEngine {
    class RigidBody2D;

    // Collision geometry only. Filtering and contact behavior are configured on RigidBody2D.
    class CollisionShape2D {
    public:
        CollisionShape2D() = default;
        virtual ~CollisionShape2D();

    protected:
        virtual void buildPolygon() = 0;
        virtual void updateBody();
        virtual void setBody(RigidBody2D* body);

        friend class RigidBody2D;
        RigidBody2D* m_rigidBody{nullptr};
        struct Impl;
        std::unique_ptr<Impl> m_impl{};

        [[nodiscard]] const b2Polygon& getNativePolygon() const;
    };

    class BoxCollisionShape2D final : public CollisionShape2D {
    public:
        BoxCollisionShape2D() : BoxCollisionShape2D(0.5f, 0.5f) {}
        BoxCollisionShape2D(float halfWidth, float halfHeight);

        void resize(float halfWidth, float halfHeight);

        [[nodiscard]] float getHalfWidth() const { return m_halfWidth; }
        [[nodiscard]] float getHalfHeight() const { return m_halfHeight; }

        void buildPolygon() override;

    private:
        float m_halfWidth{};
        float m_halfHeight{};
    };
}

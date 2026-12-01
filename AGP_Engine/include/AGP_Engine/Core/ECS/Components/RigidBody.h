#pragma once

#include <iostream>

#include "Component.h"
#include "box2d/collision.h"

namespace AGPEngine {
    class Collider;


    class Collider: public Component {

    protected:
        b2Polygon m_box2dPolygon{};
    };

    class BoxCollider: public Collider {

        BoxCollider() = default;
        BoxCollider(float halfWidth, float halfHeight):
            m_halfWidth(halfWidth), m_halfHeight(halfHeight)
        {
            m_box2dPolygon = b2MakeBox(halfWidth, halfHeight);
        }

        void resize(float halfWidth, float halfHeight) {
            m_halfWidth = halfWidth;
            m_halfHeight = halfHeight;
            m_box2dPolygon = b2MakeBox(m_halfWidth, m_halfHeight);
        }
    protected:
        float m_halfWidth{};
        float m_halfHeight{};
    };

    class RigidBody: public Component{

    public:
        enum class BodyType: uint8_t {
            Static,
            Kinematic,
            Dynamic
        };

        void onAttach(Entity *entity) override;
        RigidBody(Collider* collider) {
            if (m_owner && m_owner != collider->m_owner) {
                std::cerr << "AGP_ENGINE::RIGIDBODY: Failed to attach collider to rigidbody component. Both components must have the same owning entity.\n";
                return;
            }
            m_collider = collider;
        }

     private:
        BodyType m_type{};
        Collider* m_collider{nullptr};
    };

}



#pragma once

#include <iostream>

#include "Component.h"
#include "Transform.h"
#include "box2d/collision.h"
#include "box2d/id.h"
#include "box2d/types.h"
#include "glm/vec2.hpp"
#include "Utility/Delegate.h"

namespace AGPEngine {
    class Collider;


    class Collider: public Component {

    public:
        friend class RigidBody;
        // Temporary filter before collision masks
        struct Filter {
            uint64_t categoryBits{};
            uint64_t maxBits{};
            int groupIndex{};

            static b2Filter ToB2d(const Filter& filter);
            static Filter FromB2d(const b2Filter& filter);

            bool operator==(const Filter &) const = default;
        };

        struct Settings {

            float density{};

            Filter  filter{};                          // categoryBits, maskBits, groupIndex
            bool      enableCustomFiltering   = false;
            bool      isSensor                = false;

            bool      enableSensorEvents      = false;
            bool      enableContactEvents     = false;
            bool      enableHitEvents         = false;
            bool      enablePreSolveEvents    = false;

            bool      invokeContactCreation   = true;
            bool      updateBodyMass          = true;

            void*     userData                = nullptr;

            static Settings FromB2d(const b2ShapeDef& def);
            static b2ShapeDef ToB2d(const Settings& settings);

            bool operator==(const Settings &) const = default;

        };

        [[nodiscard]] const b2Polygon& getNativePolygon() const {return m_box2dPolygon;}

        void setSettings(const Settings& settings);
        // Changes settings that are different from the collider's current ones
        void changeSettings(const Settings& settings);
    protected:
        b2Polygon m_box2dPolygon{};
        Settings m_settings{};
    private:
        // Broadcast settings and boolean on if these settings imply recreation of the collider
        Delegate<const Settings&, bool> OnSettingsChanged{};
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

    struct PhysicsMaterial
    {
        PhysicsMaterial();
        float friction{};
        float restitution{};
        float rollingResistance{};
        float tangentSpeed{};
        uint64_t userMaterialId{};
        uint32_t customColor{};

        static b2SurfaceMaterial ToB2d(const PhysicsMaterial& mat);
        static PhysicsMaterial FromB2d(const b2SurfaceMaterial& mat);
    };

    class RigidBody final: public Component {

    public:
        enum class BodyType: uint8_t {
            Static,
            Kinematic,
            Dynamic
        };

        struct MotionLocks {
            bool linearX; // Prevent translation along x-axis
            bool linearY; // Prevent translation along y-axis
            bool angularZ; // Prevent rotation(z-axis)

            static MotionLocks b2dToMotionLocks(const b2MotionLocks& locks);
            static b2MotionLocks MotionLocksTob2d(const MotionLocks& locks);
        };

        void onAttach(Entity *entity) override;
        void onBegin(const Level& level) override;

        void changeBodyType(BodyType type);
        [[nodiscard]] BodyType getBodyType() const;

        void setCollider(Collider* collider);

        void setMotionLocks(const MotionLocks& locks);
        [[nodiscard]] const MotionLocks& getMotionLocks() const;

        void setPhysicsMaterial(const PhysicsMaterial& mat);
        const PhysicsMaterial& getPhysicsMaterial() const;
     private:
        BodyType m_type{};
        Transform* m_transform{nullptr};
        Collider* m_collider{nullptr};
        glm::vec2 m_velocity{};
        MotionLocks m_motionLocks{};
        PhysicsMaterial m_material{};
        float m_density{1.0f};
        float m_friction{0.3f};

        // Box2D variables & functions
        b2BodyId m_box2dBodyId{};
        b2ShapeId m_box2dShapeId{};

        static b2BodyType BodyTypeToBox2D(BodyType type);

        // Delegate Bindings
        ScopedBinding<Collider::Settings, bool> ColliderSettingsBinding{};
        void onColliderSettingsChanged(const Collider::Settings &settings, bool recreate);
    };

}



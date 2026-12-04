#pragma once


#include "Component.h"
#include "Transform2D.h"
#include "AGP_Engine/Physics/CollisionShape2D.h"
#include "AGP_Engine/Physics/CollisionLayer.h"
#include "box2d/collision.h"
#include "box2d/id.h"
#include "box2d/types.h"
#include "glm/vec2.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <utility>

namespace AGPEngine {

    struct PhysicsMaterial
    {
        // Default values from b2DefaultSurfaceMaterial()
        float friction = 0.6f;
        float restitution{};
        float rollingResistance{};
        float tangentSpeed{};
        uint64_t userMaterialId{};
        uint32_t customColor{};

        static b2SurfaceMaterial ToB2d(const PhysicsMaterial& mat);
        static PhysicsMaterial FromB2d(const b2SurfaceMaterial& mat);

        bool operator==(const PhysicsMaterial &) const = default;
    };

    class RigidBody2D final: public Component {
        friend class CollisionShape2D;

    public:

        enum class BodyType: uint8_t {
            Static,
            Kinematic,
            Dynamic
        };

        static b2BodyType BodyTypeToBox2D(BodyType type);
        static BodyType BodyTypeFromBox2D(b2BodyType type);

        struct MotionLocks {
            bool linearX{}; // Prevent translation along x-axis
            bool linearY{}; // Prevent translation along y-axis
            bool angularZ{}; // Prevent rotation(z-axis)

            static MotionLocks FromB2d(const b2MotionLocks& locks);
            static b2MotionLocks ToB2d(const MotionLocks& locks);

            bool operator==(const MotionLocks &) const = default;
        };

        struct Settings {
            // Defaults mirror b2DefaultBodyDef()
            BodyType type = BodyType::Static;
            // Overwritten from the Transform when the body is created
            glm::vec2 position{};
            // Rotation made up of cosine(x) and sine(y). Overwritten from the Transform when the body is created
            glm::vec2 rotation{1.0f, 0.0f};
            // Initial linear velocity
            glm::vec2 linearVelocity{};

            float angularVelocity{};
            float linearDamping{};
            float angularDamping{};

            float gravityScale = 1.0f;
            float sleepThreshold = 0.05f;
            float safetyFactor = 0.5f;

            // TODO: User data should not be in exposed in settings
            void* userData{};
            MotionLocks motionLocks{};

            bool enableSleep = true;
            bool isAwake = true;
            bool isBullet = false;
            bool allowFastRotation = false;
            bool enableContactRecycling = true;

            static b2BodyDef ToB2d(const Settings& settings);
            static Settings FromB2d(const b2BodyDef& def);

            // True if going from `from` to `to` can't be done with Box2D's runtime setters
            static bool RequiresRecreation(const Settings& from, const Settings& to);

            bool operator==(const Settings &) const = default;
        };

        struct CollisionSettings {
            float density{1.0f};
            CollisionFilter collisionFilter{};
            bool enableCustomFiltering{};
            bool isSensor{};
            bool enableSensorEvents{};
            bool enableContactEvents{};
            bool enableHitEvents{};
            bool enablePreSolveEvents{};
            bool invokeContactCreation{true};
            bool updateBodyMass{true};
            void* userData{};

            static bool RequiresRecreation(const CollisionSettings& from, const CollisionSettings& to);
            bool operator==(const CollisionSettings&) const = default;
        };

        RigidBody2D() = default;
        explicit RigidBody2D(const Settings& settings): m_settings(settings) {}
        ~RigidBody2D() override;

        // Base component function overrides
        void onAttach(Entity *entity) override;
        void onBegin(const Level& level) override;
        void fixedUpdate(float fixedTime) override;
        void onDestroy() override;

        void onEnable() override;
        void onDisable() override;

        // TODO: Something about propagating transform changes back to rigidbody(components?)
        void updateBody();

        // Helper setters and getters
        void changeBodyType(BodyType type);
        [[nodiscard]] BodyType getBodyType() const;

        template<typename Shape, typename... Args>
        requires std::derived_from<Shape, CollisionShape2D> && std::constructible_from<Shape, Args...>
        Shape* setCollisionShape(Args&&... args) {
            auto shape = std::make_unique<Shape>(std::forward<Args>(args)...);

            destroyShape();
            if (m_collisionShape) m_collisionShape->m_rigidBody = nullptr;
            m_collisionShape = std::move(shape);
            if (!m_collisionShape) return nullptr;

            m_collisionShape->m_rigidBody = this;
            if (hasNativeBody()) rebuildShape();
            return static_cast<Shape*>(m_collisionShape.get());
        }

        void clearCollisionShape();
        [[nodiscard]] CollisionShape2D* getCollisionShape() const { return m_collisionShape.get(); }

        void setPhysicsMaterial(const PhysicsMaterial& mat);
        [[nodiscard]] const PhysicsMaterial& getPhysicsMaterial() const;

        void changeCollisionSettings(const CollisionSettings& settings);
        [[nodiscard]] const CollisionSettings& getCollisionSettings() const;

        void changeSettings(const Settings& settings);
        [[nodiscard]] const Settings& getSettings() const;

        [[nodiscard]] bool hasNativeBody() const;
        [[nodiscard]] b2BodyId getNativeBodyId() const {return m_box2dBodyId;}
        [[nodiscard]] b2ShapeId getNativeShapeId() const { return m_nativeShapeId; }

        void setLinearVelocity(float x, float y);
      private:
        class PhysicsWorld2D* m_world{};
        Transform2D* m_transform{nullptr};
        Settings m_settings{};
        CollisionSettings m_collisionSettings{};
        PhysicsMaterial m_material{};

        // Box2D variables & functions
        b2BodyId m_box2dBodyId{};
        b2ShapeId m_nativeShapeId{};
        std::unique_ptr<CollisionShape2D> m_collisionShape{};

        // Destroys and recreates the native body and shape.
        void rebuildBody(bool syncFromTransform = true);
        void rebuildShape();
        void destroyBody();
        void destroyShape();

        void syncSettingsFromTransform();

        void onCollisionShapeGeometryChanged(CollisionShape2D* shape, const b2Polygon& polygon);
        void applyCollisionSettings(const CollisionSettings& previous, const CollisionSettings& current);
    };

}

#pragma once


#include "Component.h"
#include "Transform2D.h"
#include "AGP_Engine/Physics/CollisionShape2D.h"
#include "AGP_Engine/Physics/CollisionLayer.h"
#include "glm/vec2.hpp"

#include <concepts>
#include <memory>
#include <utility>

struct b2BodyId;
struct b2ShapeId;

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

        struct MotionLocks {
            bool linearX{}; // Prevent translation along x-axis
            bool linearY{}; // Prevent translation along y-axis
            bool angularZ{}; // Prevent rotation(z-axis)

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

        RigidBody2D();
        explicit RigidBody2D(const Settings& settings);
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
        requires std::constructible_from<Shape, Args...> && std::derived_from<Shape, CollisionShape2D>
        Shape* setCollisionShape(Args&&... args) {
            auto shape = std::make_unique<Shape>(std::forward<Args>(args)...);
            auto* result = shape.get();
            setCollisionShapeImpl(std::move(shape));
            return result;
        }

        void clearCollisionShape();
        [[nodiscard]] CollisionShape2D* getCollisionShape() const;

        void setPhysicsMaterial(const PhysicsMaterial& mat);
        [[nodiscard]] const PhysicsMaterial& getPhysicsMaterial() const;

        void changeCollisionSettings(const CollisionSettings& settings);
        [[nodiscard]] const CollisionSettings& getCollisionSettings() const;

        void changeSettings(const Settings& settings);
        [[nodiscard]] const Settings& getSettings() const;

        [[nodiscard]] bool hasNativeBody() const;
        [[nodiscard]] b2BodyId getNativeBodyId() const;
        [[nodiscard]] b2ShapeId getNativeShapeId() const;

        void setLinearVelocity(float x, float y);

      private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;

        void setCollisionShapeImpl(std::unique_ptr<CollisionShape2D> shape);
        void onCollisionShapeGeometryChanged(CollisionShape2D* shape);
    };

}

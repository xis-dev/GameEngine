#pragma once
#include "Component.h"
#include "box2d/types.h"
#include "AGP_Engine/Utility/Delegate.h"

namespace AGPEngine {

    // Collider is pure data + change notifications. It knows nothing about bodies/shapes;
    // the RigidBody that uses it listens to the delegates and applies changes to Box2D.
    class Collider2D: public Component {

    public:
        friend class RigidBody2D;


        // Temporary filter before collision masks
        struct Filter {

            // Default values from b2DefaultFilter()
            uint64_t categoryBits{1};
            uint64_t maskBits{UINT64_MAX};
            int groupIndex{};

            static b2Filter ToB2d(const Filter& filter);
            static Filter FromB2d(const b2Filter& filter);

            bool operator==(const Filter &) const = default;
        };

        struct Settings {
            // Defaults mirror b2DefaultShapeDef()
            float density = 1.0f;

            Filter    filter{};                     // categoryBits, maskBits, groupIndex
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
            // Note: material is owned by the RigidBody, so it's not part of this conversion
            static b2ShapeDef ToB2d(const Settings& settings);

            // True if going from `from` to `to` can't be done with Box2D's runtime setters
            // meaning the shape has to be destroyed and created again.
            static bool RequiresRecreation(const Settings& from, const Settings& to);

            bool operator==(const Settings &) const = default;
        };

        [[nodiscard]] const b2Polygon& getNativePolygon() const {return m_box2dPolygon;}

        void changeSettings(const Settings& settings);
        [[nodiscard]] const Settings& getSettings() const;


        // Collision event delegates
        Delegate<Entity*, bool> OnSensorTouched{}; // Only fires if this object is a sensor, boolean indicating begin or end
        Delegate<Entity*, bool> OnContact{}; // Only fires if this object is solid, boolean indicating begin or end

        void onDestroy() override;
    protected:
        // Call from derived classes whenever m_box2dPolygon is modified
        void notifyGeometryChanged();

        b2Polygon m_box2dPolygon{};
        Settings m_settings{};

        // Single cast delegates as multi can be quite expensive and only the RigidBody needs these
        SingleCastDelegate<const Settings&, const Settings&> OnSettingsChanged{};// previous settings and new settings
        SingleCastDelegate<const b2Polygon&> OnGeometryChanged{};
        SingleCastDelegate<> OnColliderDestroyed{};
    };
}

#pragma once

#include "Component.h"
#include "glm/vec3.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/quaternion.hpp"

#include <iostream>

namespace AGPEngine {

    struct Transform2D: public Component{

    private:
        glm::vec2 m_position{};
        glm::vec2 m_scale{1.0f};
        // z-axis rotation stored in euler angles(radians)
        float m_rotation{};
        // In screen depth of position
        float m_depth{};
        bool m_hasChanged{};

    public:
        Transform2D() = default;
        [[nodiscard]] const glm::vec2& getPosition() const {return m_position;}
        [[nodiscard]] float getDepth() const {return m_depth;}
        [[nodiscard]] const glm::vec2& getScale() const {return m_scale;}
        [[nodiscard]] float getRotation() const {return m_rotation;}

        void setPosition(const glm::vec2& pos);
        void setDepth(float depth);
        void setScale(const glm::vec2& s);

        // Set rotation in radians
        void setRotation(float rot);
        void setRotationDegrees(float rotDeg);

        void move(const glm::vec2& translation);
        void rotate(float rot);
        void rotateDegrees(float rotDeg);

        [[nodiscard]] glm::mat4 getTransform() const;

        [[nodiscard]] bool hasChanged() const {return m_hasChanged;}

    };
}

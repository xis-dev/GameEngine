//
// Created by Joni on 28/11/2026.
//

#include "AGP_Engine/Core/ECS/Components/Transform.h"
#include <glm/gtc/matrix_transform.hpp>

glm::mat4 AGPEngine::Transform::getTransform() const {
    // Model matrix is Transform * Rotation * Scale: scale first, then rotate, then translate.
    // I Changed this just to reduce the amount of matrix multis per frame
    glm::mat4 outTransform {1.0f};
    outTransform = glm::scale(outTransform, m_scale);
    outTransform = glm::toMat4(glm::quat(m_rotation)) * outTransform;
    outTransform = glm::translate(outTransform, m_position);
    return outTransform;
}
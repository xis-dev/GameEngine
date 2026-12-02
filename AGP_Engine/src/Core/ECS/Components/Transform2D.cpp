//
// Created by Joni on 28/11/2026.
//

#include "AGP_Engine/Core/ECS/Components/Transform2D.h"
#include <glm/gtc/matrix_transform.hpp>

void AGPEngine::Transform2D::setPosition(const glm::vec2 &pos) {m_position = pos;}

void AGPEngine::Transform2D::setDepth(float depth) {m_depth = depth;}

void AGPEngine::Transform2D::setScale(const glm::vec2 &s) {m_scale = s;}

void AGPEngine::Transform2D::setRotation(float rot) {m_rotation = rot;}

void AGPEngine::Transform2D::setRotationDegrees(float rotDeg) {m_rotation = glm::radians(rotDeg);}

void AGPEngine::Transform2D::move(const glm::vec2 &translation) {
    m_position += translation;
}

void AGPEngine::Transform2D::rotate(float rot) {
    m_rotation += rot;
}

void AGPEngine::Transform2D::rotateDegrees(float rotDeg) {
    m_rotation += glm::radians(rotDeg);
}

glm::mat4 AGPEngine::Transform2D::getTransform() const {
    // Model matrix is Transform * Rotation * Scale: scale first, then rotate, then translate.
    // I Changed this just to reduce the amount of matrix multis per frame
    glm::mat4 outTransform {1.0f};
    outTransform = glm::scale(outTransform, glm::vec3(m_scale, 1.0f));
    outTransform = glm::toMat4(glm::quat(glm::vec3(0.0f, 0.0f, m_rotation))) * outTransform;
    outTransform = glm::translate(outTransform, glm::vec3(m_position, m_depth));
    return outTransform;
}

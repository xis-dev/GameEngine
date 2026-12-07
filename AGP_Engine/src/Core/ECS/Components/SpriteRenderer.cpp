//
// Created by Joni on 26/11/2026.
//

#include "../../../../include/AGP_Engine/Core/ECS/Components/SpriteRenderer.h"

using namespace AGPEngine;

void SpriteRenderer::resize(float x, float y) {
    m_size = {x, y};
}

void SpriteRenderer::offSetUvs(float x, float y) {
    m_offset.x += x;
    m_offset.y += y;
}

void SpriteRenderer::setOffset(float x, float y) {
    m_offset = glm::vec2{x, y};
}

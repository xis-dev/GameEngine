//
// Created by Joni on 26/11/2026.
//

#include "../../../../include/AGP_Engine/Core/ECS/Components/Animator.h"

#include <iostream>

#include "../../../../include/AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "Core/ECS/Entity.h"

using namespace AGPEngine;

void Animator::onBegin(const Level &level) {
    Component::onBegin(level);
    if (!m_sprite) {
        if (auto* sr = m_owner->getComponent<SpriteRenderer>()) {
            m_sprite = sr;
        }
    }

}

void Animator::play(const std::shared_ptr<const Animation> &anim, bool playFromBeginning) {
    if (m_currentAnim == anim && !playFromBeginning) return;

    m_currentAnim = anim;
    m_time = 0.0f;
    m_playing = m_currentAnim != nullptr;
    if (m_sprite && m_currentAnim && m_currentAnim->sheet) m_sprite->setTexture(m_currentAnim->sheet->texture);
    applyFrame();
}

void Animator::pause() {
    m_playing = false;
}

void Animator::pauseOnAnimFrame(uint32_t frame) {
    if (m_currentAnim && m_currentAnim->frames.size() > frame) {
        m_time = static_cast<float>(frame) / m_currentAnim->fps;
        applyFrame();
        pause();
    }
}

void Animator::update(float deltaTime) {
    Component::update(deltaTime);
    if (!m_playing || !m_currentAnim || !m_sprite) return;
    m_time += deltaTime * m_speed;
    applyFrame();
}

void Animator::setSpriteRenderer(SpriteRenderer *sr) {
    if (sr->getOwner() != m_owner) {
        std::cerr << "AGP_ENGINE::ANIMATOR: Cannot set sprite renderer from a different owner.\n";
        return;
    }
    m_sprite = sr;
}

void Animator::applyFrame() {
    if (!m_currentAnim || !m_sprite || m_currentAnim->frames.empty() || m_currentAnim->fps <= 0.0f || !m_currentAnim->sheet) return;
    const auto n = m_currentAnim->frames.size();
    size_t i = m_time * m_currentAnim->fps;
    if (m_currentAnim->loop) {
        i %= n;
    }
    else if (i >= n) {
        i = n - 1;
        m_playing = false;
    }
    const auto& region = m_currentAnim->sheet->frames[m_currentAnim->frames[i]];
    m_sprite->setOffset(region.offset.x, region.offset.y);
    m_sprite->resize(region.scale.x, region.scale.y);
}

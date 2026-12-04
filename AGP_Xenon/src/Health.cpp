#include "include/Health.h"

#include <algorithm>
#include <cmath>

#include "AGP_Engine/Core/ECS/Entity.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"

using namespace AGPEngine;

bool Health::takeDamage(float amount) {
    if (m_dead || amount <= 0.0f || m_invulnerable > 0.0f) return false;

    m_current -= amount;
    m_flash = 0.08f;
    if (m_current <= 0.0f) {
        m_current = 0.0f;
        m_dead = true;
        if (onDeath) onDeath();
    }
    return true;
}

void Health::heal(float amount) {
    if (m_dead) return;
    m_current = std::min(m_max, m_current + amount);
}

void Health::update(float deltaTime) {
    Component::update(deltaTime);

    m_flash = std::max(0.0f, m_flash - deltaTime);
    m_invulnerable = std::max(0.0f, m_invulnerable - deltaTime);

    if (!m_sprite) m_sprite = m_owner->getComponent<SpriteRenderer>();
    if (!m_sprite) return;

    const bool blinkOn = m_invulnerable > 0.0f && std::fmod(m_invulnerable, 0.2f) > 0.1f;
    m_sprite->changeColor(1.0f, 1.0f, 1.0f, (m_flash > 0.0f || blinkOn) ? 0.5f : 0.0f);
}
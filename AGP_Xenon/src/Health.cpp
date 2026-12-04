//
// Created by seer on 03/12/26.
//

#include "../include/Health.h"

void Health::takeDamage(float damage) {
    m_health = std::min(m_health - damage, 0.0f);
    OnTakeDamage.broadcast(m_health);
    if (m_health <= 0) {
        OnDeath.broadcast();
    }
}

void Health::setHealth(float health) {
    m_health = health;
}

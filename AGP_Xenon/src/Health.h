#pragma once

#include <functional>
#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Utility/Delegate.h"


namespace AGPEngine {
    class SpriteRenderer;
}

// Hit points + brief invulnerability + white hit-flash. Works for the player and for enemies.
class Health : public AGPEngine::Component
{


public:
    explicit Health(float maxHealth = 1.0f) : m_max(maxHealth), m_current(maxHealth) {}

    void update(float deltaTime) override;


    // Tcrue if the damage was actually applied (false while invulnerable or already dead).
    bool takeDamage(float amount);
    void heal(float amount);
    void setInvulnerable(float seconds) { m_invulnerable = seconds; }



    [[nodiscard]] bool isDead() const { return m_dead; }
    [[nodiscard]] bool isInvulnerable() const { return m_invulnerable > 0.0f; }
    [[nodiscard]] float current() const { return m_current; }
    [[nodiscard]] float max() const { return m_max; }

    // Set by whoever creates the entity, decides what dying means (explosion, score, respawn...)
    AGPEngine::SingleCastDelegate<> OnDeath{};



private:
    float m_max{1.0f};
    float m_current{1.0f};
    float m_invulnerable{0.0f};
    float m_flash{0.0f};
    bool m_dead{false};
    AGPEngine::SpriteRenderer* m_sprite{nullptr};
};

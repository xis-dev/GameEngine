#pragma once
#include "AGP_Engine/Core/ECS/Components/Component.h"
#include "AGP_Engine/Utility/Delegate.h"


class Health: public AGPEngine::Component
{
    public:

    void takeDamage(float damage);
    void setHealth(float health);
    float getHealth() const {return m_health;}

    AGPEngine::Delegate<float> OnTakeDamage;
    AGPEngine::Delegate<> OnDeath;
private:
    float m_health{};
    float m_maxHealth{};

};

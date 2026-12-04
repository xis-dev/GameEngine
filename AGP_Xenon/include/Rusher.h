#pragma once

#include <memory>

#include "AGP_Engine/Core/ECS/Components/Animator.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "Enemy.h"

class Rusher: public Enemy
{
public:
    void onBegin(const AGPEngine::Level &level) override;
    void update(float deltaTime) override;
    void setSpeed(float speed) override;
    void activate(const glm::vec2 &position, float velocityWeight) override;

    void setDespawnY(float despawnY);
    [[nodiscard]] bool isActive() const { return m_active; }

private:
    float m_verticalDirection{1.0f};
};

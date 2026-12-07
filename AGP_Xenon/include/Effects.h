//
// Created by Joni on 04/12/2026.
//

#pragma once

#include "AGP_Engine/Core/ECS/Components/Component.h"

namespace AGPEngine {
    class SpriteRenderer;
}

// Removes its entity after `seconds` (explosions)
class Lifetime : public AGPEngine::Component {
public:
    explicit Lifetime(float seconds) : m_left(seconds) {}
    void update(float deltaTime) override;

private:
    float m_left{1.0f};
};

// Scrolls the sprite's uvs so the space background moves down the screen.
// Needs the background texture to use a Repeat sampler (see createGame in main.cpp), otherwise nothing visibly moves.
class ScrollingBackground : public AGPEngine::Component {
public:
    explicit ScrollingBackground(float uvPerSecond) : m_speed(uvPerSecond) {}
    void update(float deltaTime) override;

private:
    float m_speed{0.05f};
    AGPEngine::SpriteRenderer* m_sprite{nullptr};
};

class ParallaxRock : public AGPEngine::Component {
public:
    ParallaxRock(float speed, float halfHeight)
        : m_speed(speed), m_halfHeight(halfHeight) {}

    void update(float deltaTime) override;

private:
    float m_speed{1.0f};
    float m_halfHeight{1.0f};
};
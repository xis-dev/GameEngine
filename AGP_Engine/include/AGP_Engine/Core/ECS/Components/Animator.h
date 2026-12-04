#pragma once

#include <cstdio>
#include <memory>
#include <vector>

#include "Component.h"
#include "AGP_Engine/Resources/Texture2D.h"

namespace AGPEngine {
    class SpriteRenderer;

    struct Animation {
        std::shared_ptr<const SpriteSheet> sheet;
        std::vector<uint32_t> frames;
        float fps = 8.0f;
        bool loop = true;
    };

    class Animator: public Component
    {
    public:
        Animator() = default;
        Animator(SpriteRenderer* sr): m_sprite(sr){}
        void onBegin(const Level &level) override;
        void update(float deltaTime) override;

        void play(const std::shared_ptr<const Animation> &anim, bool playFromBeginning = false);
        void pause();
        void pauseOnAnimFrame(uint32_t frame);

        [[nodiscard]] bool isPlaying() const {return m_playing;}

        void setSpriteRenderer(SpriteRenderer* sr);

    private:
        void applyFrame();
        std::shared_ptr<const Animation> m_currentAnim{nullptr};
        SpriteRenderer* m_sprite{nullptr};
        float m_time{};
        float m_speed{1.0f};
        bool m_playing{};
    };
}

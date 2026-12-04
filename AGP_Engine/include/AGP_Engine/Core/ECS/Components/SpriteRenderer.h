#pragma once
#include "Component.h"
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"

#include "AGP_Engine/Resources/Resource.h"
#include "AGP_Engine/Resources/Texture2D.h"

namespace AGPEngine {

    class SpriteRenderer: public Component {
    public:
        SpriteRenderer() = default;
        SpriteRenderer(const ResourceHandle<Texture2D>& texture): m_texture(texture){}


        void setTexture(const ResourceHandle<Texture2D>& texture) {
            m_texture = texture;
        }

        [[nodiscard]] const ResourceHandle<Texture2D>& getTexture() const {return m_texture;}

        void resize(float x, float y);
        [[nodiscard]] const glm::vec2& getSize() const {return m_size;}

        void offSetUvs(float x, float y);
        void setOffset(float x, float y);
        [[nodiscard]] const glm::vec2& getOffset() const {return m_offset;}

        // Alpha channel determines blend factor, 1 -> color Only, 0 -> spriteColor only
        void changeColor(float r, float g, float b, float a) {m_color = glm::vec4{r,g,b,a};}
        // Alpha channel determines blend factor, 1 -> color Only, 0 -> spriteColor only
        void changeColor(const glm::vec4& color) {m_color = color;}
        [[nodiscard]] const glm::vec4& getColor() const {return m_color;}

        void setZLayer(uint32_t layer) {zLayer = layer;}
        [[nodiscard]] uint32_t getZLayer() const {return zLayer;}

        void  setFlipX(bool flip) { m_flipX = flip; }
        void  setFlipY(bool flip) { m_flipY = flip; }
        bool  getFlipX() const    { return m_flipX; }
        bool  getFlipY() const    { return m_flipY; }
        void  setFlip(bool x, bool y) { m_flipX = x; m_flipY = y; }

    private:
        // Size and offset are only relevant if the related texture has a repeat type sampler
        glm::vec2 m_size{1.0f, 1.0f};
        glm::vec2 m_offset{0.0f, 0.0f};
        glm::vec4 m_color{1.0f, 1.0f, 1.0f, 0.0f};
        bool m_flipX{false};
        bool m_flipY{false};
        // Z/Depth sorting layer, default to 1 so any idea of a background is 0
        uint32_t zLayer{1};
        ResourceHandle<Texture2D> m_texture{};
    };

}


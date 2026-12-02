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

        const ResourceHandle<Texture2D> getTexture() const {return m_texture;}
    private:
        glm::vec2 m_size{};
        glm::vec3 m_color{};
        // "z" axis rotation angle
        float m_rotation{};
        // Z/Depth sorting layer,
        uint32_t zLayer{};
        ResourceHandle<Texture2D> m_texture{};

    };

}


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
       // void DrawSprite(auto &texture, glm::vec2 position,
         //   glm::vec2 size = glm::vec2(10.0f, 10.0f), float rotate = 0.0f,
           // glm::vec3 color = glm::
            //vec3(1.0f));
    private:
        glm::vec2 m_size{};
        glm::vec3 m_color{};
        // "z" axis rotation angle
        float m_rotation{};
        // Z/Depth sorting layer, default to 1 so the idea of a "background" is 0
        int zLayer{1};
        ResourceHandle<Texture2D> m_texture{};

        // These are pretty much in renderer for now
       // Shader       shader;
        //unsigned int quadVAO;

        //void initRenderData();

    };

}


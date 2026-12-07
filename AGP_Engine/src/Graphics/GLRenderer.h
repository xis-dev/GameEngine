#pragma once

#include "AGP_Engine/Graphics/Renderer.h"
#include "AGP_Engine/Graphics/Primitives/GLQuadMesh.h"
#include "AGP_Engine/Resources/GLShader.h"
#include "AGP_Engine/Resources/ResourceManager.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"
#include "AGP_Engine/Core/Window.h"

#include <memory>
#include <utility>
#include <vector>

namespace AGPEngine {
    class GLRenderer final : public Renderer {
    public:
        GLRenderer(Window* window, int viewportWidth, int viewportHeight);
        ~GLRenderer() override = default;

        void render(const Level& level) override;
        void destroy() override;
        void changeRenderingWindow(Window* window) override;

    private:

        std::unique_ptr<GLQuadMesh> m_spriteMesh{};
        GLShader m_spriteShader{};

        struct SpriteInstanceInfo {
            glm::mat4 modelMatrix{};
            glm::vec2 uvOffset{};
            glm::vec2 uvScale{};
            glm::vec4 blendColor{};
        };

        GLBufferObject m_spriteInfoSSBO{};
        size_t m_spriteInfoSSBOCapacity{0};
        std::vector<SpriteInstanceInfo> m_spriteInfos{};
        std::vector<std::pair<SpriteInstanceInfo, const Texture2D*>> m_separateDraws{};
        std::vector<std::pair<Entity*, SpriteRenderer*>> m_separateDrawEnts{};

        ScopedBinding<int, int> m_windowResizedBinding{};
        void onWindowResized(int width, int height);
        void resizeViewport(int pixelWidth, int pixelHeight);
    };
}

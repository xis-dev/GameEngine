#pragma once

#include "AGP_Engine/Core/Window.h"
#include "AGP_Engine/Resources/Shader.h"
#include "AGP_Engine/Core/Level.h"
#include "AGP_Engine/Graphics/Camera2D.h"
#include "Primitives/GLQuadMesh.h"
#include "AGP_Engine/Resources/ResourceManager.h"
#include "AGP_Engine/Core/ECS/Components/SpriteRenderer.h"

namespace AGPEngine {

    class Renderer {


    public:
        Renderer(Window* win, int vpWidth, int vpHeight);
        ~Renderer() = default;
        
        static void Init();
        static void Shutdown();

        //Fails if GL loading or shader creation fails.
        [[nodiscard]] bool isValid() const { return m_valid; }

        void render(const Level& level);
        void destroy();
        void changeContextWindow(Window* win);

        [[nodiscard]] Camera2D& getCamera() {return m_camera;};
        [[nodiscard]] const Camera2D& getCamera() const {return m_camera;};
        // Viewport width in pixels
        [[nodiscard]] int getViewportWidth() const { return m_viewportWidth; }
        // Viewport height in pixels
        [[nodiscard]] int getViewportHeight() const { return m_viewportHeight; }

        // Reports the effective render viewport in pixels, excluding letterbox bars.
        Delegate<int, int> OnViewportResized{};

    private:
        bool m_valid{false};
        int m_viewportX{};
        int m_viewportY{};
        int m_viewportWidth{};
        int m_viewportHeight{};
        Window* m_renderWindow{nullptr};

        Camera2D m_camera{};


        // Temporary variables
        std::unique_ptr<GLQuadMesh> m_spriteMesh {nullptr};
        Shader m_spriteShader{};

        struct SpriteInstanceInfo {
            glm::mat4 modelMatrix{};
            glm::vec2 uvOffset{};
            glm::vec2 uvScale{};
            glm::vec4 blendColor{};
        };

        // Model matrices of every sprite drawn this frame, uploaded to the SSBO in one go
        GLBufferObject m_spriteInfoSSBO{};
        // Current size of the SSBO's storage in bytes, so we only reallocate when it needs to grow
        size_t m_spriteInfoSSBOCapacity{0};
        std::vector<SpriteInstanceInfo> m_spriteInfos{};

        std::vector<std::pair<SpriteInstanceInfo, const Texture2D*>> m_separateDraws{};
        // Staged buffer for entities with sprites using textures that are not in the atlas(using repeat tiling modes), these need their own draw call
        std::vector<std::pair<Entity*, SpriteRenderer*>> m_separateDrawEnts{};

        // Callback functions and bindings
        ScopedBinding<int, int> m_windowResizedBinding{};
        void onWindowResized(int width, int height);
        void resizeViewport(int pixelWidth, int pixelHeight);


    };

}

//
// Created by seer on 11/5/26.
//

#include "../../include/AGP_Engine/Graphics/Renderer.h"

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include "AGP_Engine/Utility/Utility.h"
#include "Core/ECS/Components/SpriteRenderer.h"
#include "Graphics/Primitives/Quad.h"

#include <format>
#include <algorithm>
#include <filesystem>
#include <iostream>

#include "Core/Engine.h"


namespace  AGPEngine
{
#ifdef DEBUG
    // Receives errors and warnings straight from the driver (needs the debug context requested in Window::Create)
    static void APIENTRY glDebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
                                         GLsizei length, const GLchar* message, const void* userParam)
    {
        // Notifications are very chatty and rarely useful
        if (severity == GL_DEBUG_SEVERITY_NOTIFICATION) return;

        std::cerr << "AGP_ENGINE::GL: [" << (type == GL_DEBUG_TYPE_ERROR ? "ERROR" : "WARNING")
                  << " id=" << id << "] " << message << "\n";
    }
#endif

    Renderer::Renderer(Window* win, int vpWidth, int vpHeight):
        m_viewportWidth(vpWidth), m_viewportHeight(vpHeight)
    {
        AGPASSERT(win != nullptr, "AGP_ENGINE::RENDERER: Found nullptr window while creating renderer.");

        changeContextWindow(win);

        // Lazy load glad
        static bool gladLoaded = [] {
            return gladLoadGLLoader(reinterpret_cast<GLADloadproc>(Window::GetProcAddress));
        }();


        if (!gladLoaded) {
            std::cerr << "AGP_ENGINE::RENDERER: GLAD failed to load on initialization and renderers cannot be created.\n";
            return;
        }

#ifdef DEBUG
        glEnable(GL_DEBUG_OUTPUT);
        // Synchronous so the callback fires on the offending GL call, which makes breakpoints useful
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(glDebugCallback, nullptr);
#endif

        glViewport(0, 0, vpWidth, vpHeight);
        m_camera.setViewport(vpWidth, vpHeight);

        // Transparency comes from the texture's alpha channel. Colour keyed images (like Xenon 2000's purple
        // backgrounds) get their alpha set when the texture is loaded, see ColorKey in Texture2D.h
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // Init triangle shader
        m_spriteShader = Shader(std::filesystem::path(SHADER_DIR).string() + "quad.vert", std::filesystem::path(SHADER_DIR).string() + "textured_quad.frag");
        if (!m_spriteShader.isValid())
        {
            std::cerr << "AGP_ENGINE::RENDERER: Failed to load shaders.\n";
        }
        m_spriteMesh = std::make_unique<QuadMesh>();

        m_spriteInfoSSBO = GLBufferObject::Create();
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_spriteInfoSSBO.getHandle());

        m_valid = true;

        // TODO: Temp ssbo generation
        m_spriteInfoSSBO = GLBufferObject::Create();

        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_spriteInfoSSBO.getHandle());
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_spriteInfoSSBO.getHandle());
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

        m_spriteShader.use();

    }

    void Renderer::Init()
    {
        const GLubyte* version = glGetString(GL_VERSION);
        const GLubyte* renderer = glGetString(GL_RENDERER);
        std::cout << "GL_VERSION: " << (version ? reinterpret_cast<const char*>(version) : "null") << "\n";
        std::cout << "GL_RENDERER: " << (renderer ? reinterpret_cast<const char*>(renderer) : "null") << "\n";
    }

    void Renderer::Shutdown()
    {
        //TODO: VAO and VBO cleanup here (no leaks)
    }

    void Renderer::render(const Level& level)
    {
        if (!m_valid) return;

        glClearColor(1.0f, 1.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // 1. Gather the info (model matrix + where its texture is) of every drawable entity. Everything is a sprite
        //    on the same quad, so this is all the GPU needs to know to place and texture them.
        m_spriteInfos.clear();
        m_separateSpriteInfos.clear();
        m_separateTextures.clear();

        auto* texManager = Engine::GetTextureManager();
        const bool atlasValid = texManager->atlasIsValid();

        // TODO: using zLayer and orthographic projection camera, entity position z will be changed
        for (const auto& ent: level.getEntities()) {
            if (!ent->isAlive() || !ent->transform) continue;

            auto* spriteRenderer = ent->getComponent<SpriteRenderer>();
            if (!spriteRenderer) continue;

            // No (or an unknown) texture means there is nothing to draw
            const Texture2D* sprite = texManager->get(spriteRenderer->getTexture());
            if (!sprite) continue;

            const auto& region = sprite->getTextureData().region;
            // Textures that wrap as repeat cannot draw from the atlas. Neither can textures loaded after the atlas was
            // built (their region is still empty). Those are drawn separately with their own texture bound.
            const bool inAtlas = atlasValid && !sprite->samplerIsRepeat() && region.scale.x > 0.0f && region.scale.y > 0.0f;

            const SpriteInstanceInfo info{
                .modelMatrix = ent->transform->getTransform(),
                // Sprites that are not in the atlas use their whole texture
                .uvOffset = inAtlas ? region.offset : glm::vec2{0.0f},
                .uvScale  = inAtlas ? region.scale : glm::vec2{1.0f}
            };

            if (inAtlas) {
                m_spriteInfos.push_back(info);
            } else {
                m_separateSpriteInfos.push_back(info);
                m_separateTextures.push_back(sprite);
            }
        }

        const size_t atlasCount = m_spriteInfos.size();
        const size_t separateCount = m_separateSpriteInfos.size();

        if (atlasCount + separateCount > 0) {
            // 2. Upload them in one go (atlas sprites first, then the separate ones). Only reallocate the buffer when it has to grow.
            const size_t bytes = (atlasCount + separateCount) * sizeof(SpriteInstanceInfo);
            glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_spriteInfoSSBO.getHandle());
            if (bytes > m_spriteInfoSSBOCapacity) {
                // Grow geometrically so spawning lots of entities doesn't reallocate every frame
                m_spriteInfoSSBOCapacity = std::max(bytes, m_spriteInfoSSBOCapacity * 2);
                glBufferData(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(m_spriteInfoSSBOCapacity), nullptr, GL_DYNAMIC_DRAW);
            }
            if (atlasCount > 0) {
                glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0,
                                static_cast<GLsizeiptr>(atlasCount * sizeof(SpriteInstanceInfo)), m_spriteInfos.data());
            }
            if (separateCount > 0) {
                glBufferSubData(GL_SHADER_STORAGE_BUFFER, static_cast<GLintptr>(atlasCount * sizeof(SpriteInstanceInfo)),
                                static_cast<GLsizeiptr>(separateCount * sizeof(SpriteInstanceInfo)), m_separateSpriteInfos.data());
            }
            glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_spriteInfoSSBO.getHandle());
            glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

            // 3. Draw. One call for every sprite in the atlas...
            m_spriteShader.use();
            glUniformMatrix4fv(0, 1, GL_FALSE, glm::value_ptr(m_camera.getViewProjection()));
            glActiveTexture(GL_TEXTURE0);
            // Set texture unit
            glUniform1i(1, 0);

            if (atlasCount > 0) {
                // Everything in this call comes from the atlas, so one binding covers them all
                glBindTexture(GL_TEXTURE_2D, texManager->atlasHandle);
                glUniform1i(3, 0); // Instances start at the beginning of the buffer
                m_spriteMesh->drawInstanced(static_cast<uint32_t>(atlasCount));
            }

            // ...and one call each for the ones that are not
            for (size_t i = 0; i < separateCount; ++i) {
                glBindTexture(GL_TEXTURE_2D, m_separateTextures[i]->getGPUTex().getHandle());
                glUniform1i(3, static_cast<GLint>(atlasCount + i)); // Skip to this sprite's info
                m_spriteMesh->drawInstanced(1);
            }

            glBindTexture(GL_TEXTURE_2D, 0);
            glBindVertexArray(0);
        }

        m_renderWindow->swapBuffers();

    }

    void Renderer::destroy() {

        if (m_spriteMesh) m_spriteMesh->destroy();
        m_spriteInfoSSBO.destroy();
        m_spriteShader.destroy();
    }

    void Renderer::changeContextWindow(Window* win){
        if (!win) {
            std::cerr << "AGP_ENGINE::RENDERER: Found null window while changing renderer context window.\n";
            return;
        }
        // Unbind if there was already a previous window
        if (m_renderWindow) WindowResizedBinding.unbind();

        Window::MakeRenderContext(*win);
        m_renderWindow = win;
        WindowResizedBinding = m_renderWindow->OnResized.bindScoped(this, &Renderer::onWindowResized);
    }

    void Renderer::onWindowResized(int width, int height) {
        // Width and height are in pixels. Zero when the window is minimised, nothing to draw into then.
        if (width <= 0 || height <= 0) return;

        m_viewportWidth = width;
        m_viewportHeight = height;
        glViewport(0, 0, width, height);
        // Keeps sprites from stretching: the camera adjusts how much of the world it shows horizontally
        m_camera.setViewport(width, height);
    }

}
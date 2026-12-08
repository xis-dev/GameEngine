//
// Created by seer on 11/5/26.
//

#include "GLRenderer.h"

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

#include "AGP_Engine/Utility/Utility.h"
#include "Core/ECS/Components/SpriteRenderer.h"

#include <format>
#include <algorithm>
#include <filesystem>
#include <iostream>

#include "Core/Engine.h"

namespace {
    // Helper function to apply flip transformations to a sprite's offset and scale
    void applyFlip(glm::vec2& offset, glm::vec2& scale, bool flipX, bool flipY) {
        if (flipX) { offset.x += scale.x; scale.x = -scale.x; }
        if (flipY) { offset.y += scale.y; scale.y = -scale.y; }
    }
}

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

    GLRenderer::GLRenderer(Window* win, int vpWidth, int vpHeight)
    {
        AGPASSERT(win != nullptr, "AGP_ENGINE::RENDERER: Found nullptr window while creating renderer.");

        changeRenderingWindow(win);

        // Lazy load glad
        static bool gladLoaded = [] {
            return gladLoadGLLoader(reinterpret_cast<GLADloadproc>(GLContext::GetProcAddress));
        }();


        if (!gladLoaded) {
            // TODO: Throw here, we're allowed to i believe
            std::cerr << "AGP_ENGINE::RENDERER: GLAD failed to load on initialization and renderers cannot be created.\n";
            return;
        }

#ifdef DEBUG
        glEnable(GL_DEBUG_OUTPUT);
        // Synchronous so the callback fires on the offending GL call, which makes breakpoints useful
        glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
        glDebugMessageCallback(glDebugCallback, nullptr);
#endif

        resizeViewport(vpWidth, vpHeight);

        // Transparency comes from the texture's alpha channel. Colour keyed images (like Xenon 2000's purple
        // backgrounds) get their alpha set when the texture is loaded, see ColorKey in Texture2D.h
        glEnable(GL_BLEND);
        //glEnable(GL_DEPTH_TEST);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // Init sprite shader
        m_spriteShader = GLShader("shaders/quad.vert", "shaders/textured_quad.frag");
        if (!m_spriteShader.isValid())
        {
            std::cerr << "AGP_ENGINE::RENDERER: Failed to load shaders.\n";
        }
        m_spriteMesh = std::make_unique<GLQuadMesh>();

        m_spriteInfoSSBO = GLBufferObject::Create();
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_spriteInfoSSBO.getHandle());

        m_spriteInfoSSBO = GLBufferObject::Create();

        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_spriteInfoSSBO.getHandle());
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, m_spriteInfoSSBO.getHandle());
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

        m_spriteShader.use();
        m_valid = m_spriteShader.isValid();
    }

    GLRenderer::~GLRenderer() {
        destroy();
    }

    void GLRenderer::render(const Level& level)
    {
        if (!m_valid) return;
        auto* context = m_renderWindow ? m_renderWindow->getGLContext() : nullptr;
        if (!context || !context->makeCurrent()) {
            std::cerr << "AGP_ENGINE::GL_RENDERER: Failed to make the rendering context current.\n";
            return;
        }

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Use shader and set uniforms that will be constant within all draw calls
        m_spriteShader.use();
        m_spriteShader.setUniform("uVPMatrix", m_camera.getViewProjection());
        glActiveTexture(GL_TEXTURE0);
        // Set texture unit
        m_spriteShader.setUniform("uSprite", 0);
        m_spriteShader.setUniform("uUseAtlas", false);

        // 1. Gather the info (model matrix + where its texture is) of every drawable entity. Everything is a sprite
        //    on the same quad, so this is all the GPU needs to know to place and texture them.
        m_spriteInfos.clear();
        m_separateDraws.clear();

        auto* texManager = Engine::GetTextureManager();
        const bool atlasValid = texManager->atlasIsValid();
        uint32_t atlasHandle = texManager->getAtlasHandle();

        for (const auto& ent: level.getEntities()) {

            auto* spriteRenderer = ent->getComponent<SpriteRenderer>();
            if (!spriteRenderer) continue;

            // No (or an unknown) texture means there is nothing to draw
            const Texture2D* sprite = texManager->get(spriteRenderer->getTexture());
            if (!sprite) continue;

            // TODO: Theres a "bug" wherein spritesheets logically cannot be repeat and must be in the atlas however they can

            auto spriteOffset = spriteRenderer->getOffset();
            auto spriteScale = spriteRenderer->getSize();
            // Textures that wrap as repeat cannot draw from the atlas. Neither can textures loaded after the atlas was
            // built (their region is still empty). Those are drawn separately with their own texture bound.
            const bool inAtlas = atlasValid && !sprite->getSamplerInfo().samplerIsRepeat();

            ent->transform->setDepth(spriteRenderer->getZLayer());
            // TODO: Draw first here
            if (!inAtlas) {
                glm::vec2 uvOffset = spriteOffset;
                glm::vec2 uvScale  = spriteScale;
                applyFlip(uvOffset, uvScale, spriteRenderer->getFlipX(), spriteRenderer->getFlipY());
                auto spriteInfo = SpriteInstanceInfo{
                    .modelMatrix = ent->transform->getTransform(),
                    .uvOffset = uvOffset,
                // This sprite's texture is not atlased, it can use sprite size for scale
                    .uvScale = uvScale,
                    .blendColor = spriteRenderer->getColor()};

                m_spriteShader.setUniform("uSingleInstanceInfo.mModelMatrix", spriteInfo.modelMatrix);
                m_spriteShader.setUniform("uSingleInstanceInfo.uvOffset", spriteInfo.uvOffset);
                m_spriteShader.setUniform("uSingleInstanceInfo.uvScale", spriteInfo.uvScale);
                glBindTexture(GL_TEXTURE_2D, sprite->getGPUTex().getHandle());
                m_spriteMesh->drawInstanced(1);
                continue;
            }

            const auto& region = sprite->getTextureData().region;
            glm::vec2 uvOffset = region.offset + spriteOffset * region.scale;
            glm::vec2 uvScale  = region.scale * spriteScale;
            applyFlip(uvOffset, uvScale, spriteRenderer->getFlipX(), spriteRenderer->getFlipY());

            m_spriteInfos.emplace_back(SpriteInstanceInfo{
                .modelMatrix = ent->transform->getTransform(),
                // Sprites that are not in the atlas use their whole texture
                .uvOffset = uvOffset,
                .uvScale  = uvScale,
                .blendColor = spriteRenderer->getColor(),
            });
        }

        glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_spriteInfoSSBO.getHandle());
        const size_t ssboRequiredBytes = m_spriteInfos.size() * sizeof(SpriteInstanceInfo);
        if (ssboRequiredBytes > m_spriteInfoSSBOCapacity) {
            // Grow geometrically so spawning lots of entities doesn't reallocate every frame
            m_spriteInfoSSBOCapacity = std::max(ssboRequiredBytes, m_spriteInfoSSBOCapacity * 2);
            glBufferData(GL_SHADER_STORAGE_BUFFER, static_cast<GLsizeiptr>(m_spriteInfoSSBOCapacity), nullptr, GL_DYNAMIC_DRAW);
        }

        if (!m_spriteInfos.empty()) {

           m_spriteShader.setUniform("uUseAtlas", true);
            // Upload the atlas sprites first
            glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, static_cast<GLsizeiptr>(ssboRequiredBytes), m_spriteInfos.data());

            // Everything in this call comes from the atlas, so one binding covers them all
            glBindTexture(GL_TEXTURE_2D, atlasHandle);
            //glUniform1i(3, 0); // Instances start at the beginning of the buffer
            m_spriteMesh->drawInstanced(m_spriteInfos.size());
        }

        // Unbind ssbo, texture and vao
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindVertexArray(0);
        m_renderWindow->swapBuffers();
    }

    void GLRenderer::destroy() {
        if (!m_spriteMesh && !m_spriteInfoSSBO.isValid() && !m_spriteShader.isValid()) {
            m_valid = false;
            return;
        }

        auto* context = m_renderWindow ? m_renderWindow->getGLContext() : nullptr;
        if (!context || !context->makeCurrent()) {
            std::cerr << "AGP_ENGINE::GL_RENDERER: Cannot destroy renderer resources without a current context.\n";
            return;
        }

        if (m_spriteMesh) m_spriteMesh->destroy();
        m_spriteMesh.reset();
        m_spriteInfoSSBO.destroy();
        m_spriteShader.destroy();
        m_valid = false;
    }

    void GLRenderer::changeRenderingWindow(Window* win){
        if (!win) {
            std::cerr << "AGP_ENGINE::RENDERER: Found null window while changing renderer context window.\n";
            return;
        }
        auto* context = win->getGLContext();
        if (!context || !context->makeCurrent()) {
            std::cerr << "AGP_ENGINE::GL_RENDERER: Failed to activate the window's GL context.\n";
            return;
        }

        if (m_renderWindow) m_windowResizedBinding.unbind();

        m_renderWindow = win;
        m_windowResizedBinding = m_renderWindow->OnResized.bindScoped(this, &GLRenderer::onWindowResized);
        int pixelWidth{}, pixelHeight{};
        m_renderWindow->getPixelSize(pixelWidth, pixelHeight);
        if (m_valid) resizeViewport(pixelWidth, pixelHeight);
    }

    void GLRenderer::onWindowResized(int, int) {
        if (!m_renderWindow) return;
        int pixelWidth{}, pixelHeight{};
        m_renderWindow->getPixelSize(pixelWidth, pixelHeight);
        resizeViewport(pixelWidth, pixelHeight);
    }

    void GLRenderer::resizeViewport(int pixelWidth, int pixelHeight) {
        if (pixelWidth <= 0 || pixelHeight <= 0) return;
        auto* context = m_renderWindow ? m_renderWindow->getGLContext() : nullptr;
        if (!context || !context->makeCurrent()) {
            std::cerr << "AGP_ENGINE::GL_RENDERER: Cannot resize the viewport without a current context.\n";
            return;
        }

        const int viewportWidth = std::min(pixelWidth, pixelHeight);
        const int viewportHeight = viewportWidth;
        const int viewportX = (pixelWidth - viewportWidth) / 2;
        const int viewportY = (pixelHeight - viewportHeight) / 2;

        glViewport(viewportX, viewportY, viewportWidth, viewportHeight);
        updateViewport(viewportX, viewportY, viewportWidth, viewportHeight);
    }

}
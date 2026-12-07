#pragma once

#include "AGP_Engine/Graphics/Camera2D.h"
#include "AGP_Engine/Utility/Delegate.h"

namespace AGPEngine {
    class Level;
    class Window;

    class Renderer {
    public:
        virtual ~Renderer() = default;

        [[nodiscard]] virtual bool isValid() const {return m_valid;}
        virtual void render(const Level& level) = 0;
        virtual void destroy() = 0;
        virtual void changeRenderingWindow(Window* window) = 0;

        [[nodiscard]] Camera2D& getCamera() { return m_camera; }
        [[nodiscard]] const Camera2D& getCamera() const { return m_camera; }
        [[nodiscard]] int getViewportWidth() const { return m_viewportWidth; }
        [[nodiscard]] int getViewportHeight() const { return m_viewportHeight; }
        [[nodiscard]] std::pair<int, int> getViewportSize() const { return {m_viewportWidth, m_viewportHeight}; }
        [[nodiscard]] std::pair<int, int> getViewportPosition() const { return {m_viewportX, m_viewportY}; }

        Delegate<int, int> OnViewportResized{};

    protected:
        void updateViewport(int pixelX, int pixelY, int pixelWidth, int pixelHeight) {
            m_viewportX = pixelX;
            m_viewportY = pixelY;
            m_viewportWidth = pixelWidth;
            m_viewportHeight = pixelHeight;
            m_camera.setViewport(pixelWidth, pixelHeight, pixelX, pixelY);
            OnViewportResized.broadcast(pixelWidth, pixelHeight);
        }

        int m_viewportX{};
        int m_viewportY{};
        int m_viewportWidth{};
        int m_viewportHeight{};
        Camera2D m_camera{};
        Window* m_renderWindow{nullptr};

        bool m_valid{false};
    };
}

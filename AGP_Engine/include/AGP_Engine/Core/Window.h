#pragma once

#include <expected>
#include <memory>
#include <string>
#include <utility>

#include "../../../src/Graphics/OpenGL/GLContext.h"
#include "AGP_Engine/Utility/Delegate.h"
#include "AGP_Engine/Utility/Utility.h"

union SDL_Event;

namespace AGPEngine {
    class Window {
    public:
        Window();
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) noexcept;
        Window& operator=(Window&&) noexcept;
        ~Window();

        static void InitializeBackend();
        [[nodiscard]] static std::expected<Window, Error<Window>> Create(const std::string& title, int width, int height);
        static void CleanupBackend();

        [[nodiscard]] GLContext* getGLContext() const;
        void swapBuffers() const;

        [[nodiscard]] std::pair<int, int> getSize() const;
        void getPixelSize(int& width, int& height) const;
        [[nodiscard]] std::pair<float, float> getMetersSize() const;
        void setVsync(bool enabled);

        [[nodiscard]] bool isValid() const;
        void destroy();
        void requestClose();

        Delegate<const SDL_Event&> OnEvent{};
        Delegate<int, int> OnResized{};
        Delegate<> OnClosed{};
        Delegate<bool> OnMinimizedState{};

        void pollEvents();
        [[nodiscard]] bool shouldClose() const;

    private:
        struct Impl;
        // Private constructor for easier init in window
        Window(std::unique_ptr<Impl> impl);

        std::unique_ptr<Impl> m_impl;

        bool m_shouldClose{};
        static bool BackendIsInitialized;

        void startCloseWindow();
    };
}

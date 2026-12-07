#pragma once


#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h> //Just a guarantee events won't break
#include <expected>
#include <string>

#include "AGP_Engine/Utility/Utility.h"
#include "AGP_Engine/Utility/Delegate.h"

namespace AGPEngine {

    class Window {

    public:
        Window() = default;
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        Window(Window&&) noexcept;
        Window& operator=(Window&&) noexcept;

        ~Window();

        // Initialization for the overall window backend to allow creation of windows
        // Must be called before any window creation
        static void InitializeBackend();
        
        // Window creation may fail, expected to error handle on failure
        [[nodiscard]]static std::expected<Window, Error<Window>> Create(const std::string& title, int width, int height);
        static void CleanupBackend();
        [[nodiscard]] static void* GetProcAddress(const char* name) ;
        static void MakeRenderContext(const Window& window);

        void swapBuffers() const;
        [[nodiscard]] SDL_Window* getNativeWindow() const { return m_sdlWindow; }

        [[nodiscard]] std::pair<int, int> getSize() const;
        void getPixelSize(int& w, int& h) const;
        [[nodiscard]] std::pair<float, float> getMetersSize() const;
        void setVsync(bool on);

        [[nodiscard]] bool isValid() const;

        void destroy();


        void requestClose();

        // Delegates
        Delegate<SDL_Event> OnEvent{};
        Delegate<int, int> OnResized{};
        Delegate<> OnClosed{};
        Delegate<bool> OnMinimizedState{}; // Returns true if minimized

        void pollEvents();
        bool shouldClose() const;
    private:
        // Private constructor to easily construct from SDL windows
        explicit Window(SDL_Window* sdlWindow, SDL_GLContext sdlContext): m_sdlWindow(sdlWindow), m_glContext(sdlContext){}


    private:
        SDL_Window* m_sdlWindow{nullptr};
        SDL_GLContext m_glContext{nullptr};
        static bool BackendIsInitialized;
        bool m_shouldClose{false};

        void startCloseWindow();
    };
}


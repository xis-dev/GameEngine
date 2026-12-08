#include "AGP_Engine/Core/Window.h"

#include <SDL3/SDL.h>

#include <iostream>
#include <utility>

#include "AGP_Engine/Physics/PhysicsWorld2D.h"
#include "Graphics/OpenGL/GLContext.h"

namespace AGPEngine {

struct Window::Impl {
    SDL_Window* nativeWindow{};
    std::unique_ptr<GLContext> glContext{};

    ~Impl() {
        glContext.reset();
        if (nativeWindow) SDL_DestroyWindow(nativeWindow);
    }
};

bool Window::BackendIsInitialized = false;

Window::Window() = default;
Window::Window(std::unique_ptr<Impl> impl) : m_impl(std::move(impl)) {}
Window::Window(Window&&) noexcept = default;
Window& Window::operator=(Window&&) noexcept = default;
Window::~Window() = default;

void Window::InitializeBackend() {
    if (BackendIsInitialized) return;
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "AGP_ENGINE::WINDOW: SDL_Init failed: " << SDL_GetError() << '\n';
        return;
    }
    BackendIsInitialized = true;
}

std::expected<Window, Error<Window>> Window::Create(
    const std::string& title, int width, int height) {
    InitializeBackend();
    if (!BackendIsInitialized) {
        return std::unexpected{Error<Window>{.message = std::string("SDL_Init failed: ") + SDL_GetError()}};
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

#ifdef DEBUG
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);
#endif

    auto impl = std::make_unique<Impl>();
    impl->nativeWindow = SDL_CreateWindow(
        title.c_str(), width, height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!impl->nativeWindow) {
        return std::unexpected{Error<Window>{
            .message = std::string("SDL_CreateWindow failed: ") + SDL_GetError()}};
    }

    impl->glContext.reset();
    impl->glContext = std::unique_ptr<GLContext>(new GLContext(impl->nativeWindow));

    if (!impl->glContext->isValid()) {
        return std::unexpected{Error<Window>{
            .message = std::string("SDL_GL_CreateContext failed: ") + SDL_GetError()}};
    }

    if (!impl->glContext->makeCurrent()) {
        return std::unexpected{Error<Window>{
            .message = std::string("SDL_GL_MakeCurrent failed: ") + SDL_GetError()}};
    }

    return Window{std::move(impl)};
}

void Window::CleanupBackend() {
    if (!BackendIsInitialized) return;
    SDL_Quit();
    BackendIsInitialized = false;
}

bool RendererWindowAccess::makeContextCurrent(const Window* window) {
    return window && window->m_impl && window->m_impl->glContext && window->m_impl->glContext->makeCurrent();
}

void* RendererWindowAccess::getProcAddress(const char* name) {
    return GLContext::GetProcAddress(name);
}

void Window::swapBuffers() const {
    if (m_impl && m_impl->glContext) m_impl->glContext->swapBuffers();
}

std::pair<int, int> Window::getSize() const {
    if (!m_impl || !m_impl->nativeWindow) return {0, 0};
    int width{}, height{};
    SDL_GetWindowSize(m_impl->nativeWindow, &width, &height);
    return {width, height};
}

void Window::getPixelSize(int& width, int& height) const {
    width = 0;
    height = 0;
    if (m_impl && m_impl->nativeWindow) {
        SDL_GetWindowSizeInPixels(m_impl->nativeWindow, &width, &height);
    }
}

std::pair<float, float> Window::getMetersSize() const {
    int width{}, height{};
    getPixelSize(width, height);
    return {
        PhysicsWorld2D::Units::toMeters(static_cast<float>(width)),
        PhysicsWorld2D::Units::toMeters(static_cast<float>(height))
    };
}

void Window::setVsync(bool enabled) {
    if (m_impl && m_impl->glContext && !m_impl->glContext->setVsync(enabled)) {
        std::cerr << "AGP_ENGINE::WINDOW: Failed to set swap interval: " << SDL_GetError() << '\n';
    }
}

bool Window::isValid() const {
    return m_impl && m_impl->nativeWindow && m_impl->glContext && m_impl->glContext->isValid();
}

void Window::destroy() {
    m_impl.reset();
}

void Window::startCloseWindow() {
    m_shouldClose = true;
    OnClosed.broadcast();
}

void Window::requestClose() {
    startCloseWindow();
}

void Window::pollEvents() {
    if (!m_impl || !m_impl->nativeWindow) return;

    SDL_Event event;
    const SDL_WindowID windowId = SDL_GetWindowID(m_impl->nativeWindow);
    while (SDL_PollEvent(&event)) {
        OnEvent.broadcast(event);
        if (event.type == SDL_EVENT_QUIT) {
            startCloseWindow();
            continue;
        }

        switch (event.type) {
            case SDL_EVENT_KEY_DOWN:
                if (event.key.windowID == windowId && event.key.scancode == SDL_SCANCODE_ESCAPE) {
                    OnClosed.broadcast();
                }
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                if (event.window.windowID == windowId) {
                    OnResized.broadcast(event.window.data1, event.window.data2);
                }
                break;
            case SDL_EVENT_WINDOW_MINIMIZED:
                if (event.window.windowID == windowId) OnMinimizedState.broadcast(true);
                break;
            case SDL_EVENT_WINDOW_RESTORED:
                if (event.window.windowID == windowId) OnMinimizedState.broadcast(false);
                break;
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                if (event.window.windowID == windowId) startCloseWindow();
                break;
            default:
                break;
        }
    }
}

bool Window::shouldClose() const {
    return m_shouldClose;
}

}

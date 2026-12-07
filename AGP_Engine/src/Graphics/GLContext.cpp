#include "AGP_Engine/Graphics/GLContext.h"

#include <SDL3/SDL.h>

#include <iostream>

namespace AGPEngine {

struct GLContext::Impl {
    explicit Impl(void* window): nativeWindow(static_cast<SDL_Window*>(window)),
                                 nativeContext(SDL_GL_CreateContext(nativeWindow)) {}

    SDL_Window* nativeWindow{};
    SDL_GLContext nativeContext{};
};

GLContext::GLContext(void* nativeWindow): m_impl(std::make_unique<Impl>(nativeWindow)) {}

GLContext::~GLContext() {
    if (m_impl && m_impl->nativeContext) {
        SDL_GL_DestroyContext(m_impl->nativeContext);
    }
}

bool GLContext::isValid() const {
    return m_impl && m_impl->nativeContext;
}

bool GLContext::isCurrent() const {
    return isValid() && SDL_GL_GetCurrentContext() == m_impl->nativeContext;
}

bool GLContext::makeCurrent() const {
    if (!isValid()) return false;
    return isCurrent() || SDL_GL_MakeCurrent(m_impl->nativeWindow, m_impl->nativeContext);
}

bool GLContext::setVsync(bool enabled) const {
    if (!makeCurrent()) return false;
    return SDL_GL_SetSwapInterval(enabled ? 1 : 0);
}

void GLContext::swapBuffers() const {
    if (!makeCurrent()) {
        std::cerr << "AGP_ENGINE::GL_CONTEXT: Failed to make context current before swapping: " << SDL_GetError() << '\n';
        return;
    }
    SDL_GL_SwapWindow(m_impl->nativeWindow);
}

void* GLContext::GetProcAddress(const char* name) {
    return reinterpret_cast<void*>(SDL_GL_GetProcAddress(name));
}

}

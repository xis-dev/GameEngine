#pragma once

#include <memory>

namespace AGPEngine {
    class Window;

    class RendererWindowAccess {
    public:
        [[nodiscard]] static bool makeContextCurrent(const Window* window);
        [[nodiscard]] static void* getProcAddress(const char* name);
    };

    class GLContext {
    public:
        GLContext(const GLContext&) = delete;
        GLContext& operator=(const GLContext&) = delete;
        ~GLContext();

        [[nodiscard]] bool isValid() const;
        [[nodiscard]] bool makeCurrent() const;
        [[nodiscard]] bool isCurrent() const;
        [[nodiscard]] bool setVsync(bool enabled) const;
        void swapBuffers() const;

        [[nodiscard]] static void* GetProcAddress(const char* name);

    private:
        friend class Window;
        explicit GLContext(void* nativeWindow);

        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}

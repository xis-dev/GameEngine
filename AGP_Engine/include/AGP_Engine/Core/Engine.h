#pragma once

#include <memory>
#include <string>

#include "AGP_Engine/Graphics/Renderer.h"
#include "AGP_Engine/Core/Window.h"
#include "AGP_Engine/Input/InputManager.h"
#include "Level.h"
#include "AGP_Engine/Resources/TextureManager.h"
#include "AGP_Engine/Physics/PhysicsWorld2D.h"


namespace AGPEngine{
    // Start point
    void createGame();
}

namespace AGPEngine {
    class Engine {

    public:
        Engine(int winWidth, int winHeight, const std::string& winTitle, bool runOnInit = true);
        ~Engine();

        bool init(int winWidth, int winHeight, const std::string &winTitle);
        void run(Level &level);
        void shutdown();

        [[nodiscard]] bool isValid() const;

        // Only works if isValid() is true. We can reach the camera via getRenderer().getCamera()
        [[nodiscard]] Renderer& getRenderer() { return *m_renderer; }

        [[nodiscard]] InputManager& getInputM() { return *m_input; }

        void requestQuitGame();

        // These are temporary hacks to get sprites up
        static Engine* Get() {return Instance;}
        static TextureManager* GetTextureManager() {return Instance->m_textureManager.get();}
        static PhysicsWorld2D* GetPhysicsWorld() {return Instance->m_physicsWorld.get();}

    private:
        // Engine has been initialized and is in a valid state to be destroyed
        bool valid{};

        std::unique_ptr<Window> m_window{nullptr};
        std::unique_ptr<InputManager> m_input{nullptr};
        std::unique_ptr<Renderer> m_renderer{nullptr};
        std::unique_ptr<TextureManager> m_textureManager{nullptr};
        std::unique_ptr<PhysicsWorld2D> m_physicsWorld{nullptr};

        static Engine* Instance;

        float m_fixedUpdateAccumulator{};
        static constexpr double FixedTimeStep = 1.0f / 60.0f;
        static constexpr double MaxFrameTime = 0.25f;
    };
}

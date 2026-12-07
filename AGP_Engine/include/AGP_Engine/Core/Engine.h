#pragma once

#include <memory>
#include <string>

#include "EngineConfig.h"
#include "AGP_Engine/Graphics/Renderer.h"
#include "AGP_Engine/Core/Window.h"
#include "AGP_Engine/Input/InputManager.h"
#include "Level.h"
#include "AGP_Engine/Resources/TextureManager.h"
#include "AGP_Engine/Physics/PhysicsWorld2D.h"



namespace AGPEngine {
    class Game;
    // Start point
    std::unique_ptr<Game> createGame();

    class Engine {

    public:
        Engine(const EngineConfig& config);
        ~Engine();

        bool init(int winWidth, int winHeight, const std::string &winTitle);
        void run(std::unique_ptr<Level> level);
        void shutdown();

        [[nodiscard]] bool isValid() const;


        void requestQuitGame() const;

        // Get helpers
        static Engine* Get() {return Instance;}
        static TextureManager* GetTextureManager() {return Instance->m_textureManager.get();}
        static Window* GetWindow() {return Instance->m_window.get();}
        static InputManager& GetInputManager() { return *Instance->m_inputManager; }
        static Renderer* GetRenderer() { return Instance->m_renderer.get(); }

        // Non static get helpers
        [[nodiscard]] TextureManager* getTextureManager() const { return m_textureManager.get(); }
        [[nodiscard]] Window* getWindow() const { return m_window.get(); }
        [[nodiscard]] InputManager& getInputManager() const { return *m_inputManager; }
        [[nodiscard]] Renderer* getRenderer() const { return m_renderer.get(); }

    private:
        // Engine has been initialized and is in a valid state to be destroyed
        bool valid{};

        std::unique_ptr<Level> m_currentLevel{nullptr};
        std::unique_ptr<Window> m_window{nullptr};
        std::unique_ptr<InputManager> m_inputManager{nullptr};
        std::unique_ptr<TextureManager> m_textureManager{nullptr};
        std::unique_ptr<Renderer> m_renderer{nullptr};

        static Engine* Instance;

        float m_fixedUpdateAccumulator{};
        static constexpr double FixedTimeStep = 1.0f / 60.0f;
        // Cap Deltatime at 1s, so dragging the window or hitting a breakpoint doesn't result in a huge update when the loop resumes
        static constexpr double MaxFrameTime = 0.1f;
    };
}

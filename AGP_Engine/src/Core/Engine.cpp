#include "Core/Engine.h"
#include "../Graphics/OpenGL/GLRenderer.h"
#include <algorithm>
#include <iostream>
#include "SDL3/SDL.h"



using namespace AGPEngine;
Engine* Engine::Instance = nullptr;

Engine::Engine(const EngineConfig &config) {

    if (Instance != nullptr) {
        std::cerr << "AGP_ENGINE: There can only be one valid engine instance\n";
        return;
    }

    if (!init(config.windowWidth, config.windowHeight, config.windowTitle)) {
        return;
    }

    Instance = this;
}

Engine::~Engine() {
    if (valid) {
        shutdown();
    }
}

bool Engine::init(int winWidth, int winHeight, const std::string &winTitle) {

    auto win = Window::Create(winTitle, winWidth, winHeight);
    if (!win) {
        std::cerr << "AGP_ENGINE: Failed to initialize engine.\n" << win.error().message << "\n";
        valid = false;
        return valid;
    }

    m_window = std::make_unique<Window>(std::move(win.value()));
    //m_window->OnClosed.bindFunction(this, &Engine::shutdown);
    m_window->setVsync(true);

    m_inputManager = std::make_unique<InputManager>();
    m_inputManager->attach(*m_window);


    int pixelW = winWidth;
    int pixelH = winHeight;
    m_window->getPixelSize(pixelW, pixelH);


    m_renderer = std::make_unique<GLRenderer>(m_window.get(), pixelW, pixelH);
    if (!m_renderer->isValid())
    {
        std::cerr << "AGP_ENGINE: Engine Initialization Failed: Renderer could not be created.\n";
        shutdown();
        valid = false;
        return valid;
    }

    m_textureManager = std::make_unique<TextureManager>();
    m_inputManager = std::make_unique<InputManager>();

    valid = true;
    return valid;
    

   
}

void Engine::run(std::unique_ptr<Level> level) {

    if (!level) {
        std::cerr << "AGP_ENGINE: Level cannot be null!\n";
        return;
    }

    m_currentLevel = std::move(level);

    if (!valid) {
        std::cerr << "AGP_ENGINE: Engine cannot run in an invalid state! It likely has not been initialized or failed to initialize.\n";
        return;
    }

    // Deltatime measured with the high res counter
    const auto counterFrequency = static_cast<double>(SDL_GetPerformanceFrequency());
    uint64_t lastCounter = SDL_GetPerformanceCounter();

    m_textureManager->buildAtlas();
    m_inputManager->attach(*m_window);

    m_currentLevel->begin();
    while (!m_window->shouldClose()) {
        const uint64_t currentTime = SDL_GetPerformanceCounter();
        const double deltaTime = std::min(static_cast<float>(static_cast<double>(currentTime - lastCounter) / counterFrequency), (float)MaxFrameTime);
        lastCounter = currentTime;

        m_fixedUpdateAccumulator += std::min(deltaTime, MaxFrameTime);

        m_inputManager->beginFrame();
        m_window->pollEvents();

        while (m_fixedUpdateAccumulator >= FixedTimeStep) {
            m_currentLevel->fixedUpdate(FixedTimeStep);
            m_fixedUpdateAccumulator -= FixedTimeStep;
        }

        m_currentLevel->update(deltaTime);
        m_renderer->render(*m_currentLevel);

        m_currentLevel->updateEnd();
    }

    shutdown();
}

void Engine::shutdown() {

    m_renderer.reset();
    m_textureManager.reset();
    m_inputManager.reset();
    m_currentLevel.reset();
    m_window.reset();

    Window::CleanupBackend();

    valid = false;
    if (Instance == this) Instance = nullptr;
}

bool Engine::isValid() const { return valid; }

void Engine::requestQuitGame() const {
    if (m_window) m_window->requestClose();
}

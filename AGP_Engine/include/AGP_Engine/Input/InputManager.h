#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

#include <SDL3/SDL_events.h>
#include <glm/vec2.hpp>

#include "AGP_Engine/Utility/Delegate.h"

namespace AGPEngine {

    class Window;

    // Physical keys. Values match SDL's scancodes, but game code never
    // needs to include SDL. These are positions on the keyboard, not characters: Key::W is the key where W sits
    // on a QWERTY layout, so WASD controls keep working on AZERTY keyboards.
    enum class Key : uint16_t {
        Unknown = 0,

        A = 4, B, C, D, E, F, G, H, I, J, K, L, M, N, O, P, Q, R, S, T, U, V, W, X, Y, Z,
        Num1 = 30, Num2, Num3, Num4, Num5, Num6, Num7, Num8, Num9, Num0,

        Enter = 40,
        Escape = 41,
        Backspace = 42,
        Tab = 43,
        Space = 44,

        F1 = 58, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,

        Insert = 73,
        Home = 74,
        PageUp = 75,
        Delete = 76,
        End = 77,
        PageDown = 78,

        Right = 79,
        Left = 80,
        Down = 81,
        Up = 82,

        LeftCtrl = 224,
        LeftShift = 225,
        LeftAlt = 226,
        RightCtrl = 228,
        RightShift = 229,
        RightAlt = 230,
    };

    // Values match SDL's mouse button numbers
    enum class MouseButton : uint8_t {
        Left = 1,
        Middle = 2,
        Right = 3,
        X1 = 4,
        X2 = 5,
    };

    enum class GamepadButton : uint8_t
    {
     South = 0,   // A / Cross
     East,        // B / Circle
     West,        // X / Square
     North,       // Y / Triangle
     Back,
     Guide,
     Start,
     LeftStick,
     RightStick,
     LeftShoulder,
     RightShoulder,
     DPadUp,
     DPadDown,
     DPadLeft,
     DPadRight,
     Misc1,
     Paddle1,
     Paddle2,
     Paddle3,
     Paddle4,
     Touchpad,
     MAX
    };

    enum class GamepadAxis : uint8_t {
        LeftX = 0,
        LeftY,
        RightX,
        RightY,
        LeftTrigger,
        RightTrigger,
        MAX
    };


    // Keeps track of the keyboard and mouse. The engine owns one, used with Engine::GetInput().
    //
    // Each frame the engine calls beginFrame(), then the window feeds it every event it polls, so by the time
    // levels and components update, the state below describes the frame that is about to be simulated:
    //
    //   isKeyDown       - held right now (use for movement)
    //   wasKeyPressed   - went down during this frame (use for one-shot actions like firing; OS key repeat is ignored)
    //   wasKeyReleased  - went up during this frame
    //
    //I was trying to prevent Alt+Tab edge cases, but i don't think it's worth it at this time
    class InputManager {

    public:
        // SDL scancode Buffer
        static constexpr size_t KeyCount = 512;
        static constexpr size_t MouseButtonCount = 8;

        InputManager() = default;

        // Bound to this, so it cannot be copied or moved
        InputManager(const InputManager&) = delete;
        InputManager& operator=(const InputManager&) = delete;
        InputManager(InputManager&&) = delete;
        InputManager& operator=(InputManager&&) = delete;

        // Starts listening to window events.
        void attach(Window& window);
        void detach();

        // Call once per frame, before the window polls its events: forgets last frame's pressed/released states and mouse movement
        void beginFrame();

        // Normally only called by the window through the binding made in attach()
        void handleEvent(SDL_Event event); //For some reason. SDL_Event expects a value rather than a reference


        [[nodiscard]] bool isKeyDown(Key key) const;
        [[nodiscard]] bool wasKeyPressed(Key key) const;
        [[nodiscard]] bool wasKeyReleased(Key key) const;


        void addAxis(const std::string& name, Key negative, Key positive);
        // e.g. getAxis(Key::Left, Key::Right)
        [[nodiscard]] float getAxis(Key negative, Key positive) const;
        [[nodiscard]] float getAxis(const std::string& name) const;

        // Mouse
        [[nodiscard]] bool isMouseButtonDown(MouseButton button) const;
        [[nodiscard]] bool wasMouseButtonPressed(MouseButton button) const;
        [[nodiscard]] bool wasMouseButtonReleased(MouseButton button) const;

        // In window pixels with the origin at the top left, the same space as Camera2D::screenToWorld expects
        [[nodiscard]] const glm::vec2& getMousePosition() const { return m_mousePosition; }
        // Pixels moved since the last frame
        [[nodiscard]] const glm::vec2& getMouseDelta() const { return m_mouseDelta; }
        // Scroll amount this frame, positive when scrolling up/away from the user
        [[nodiscard]] float getMouseWheel() const { return m_mouseWheel; }

    private:
        struct ButtonState {
            bool down{false};
            bool pressed{false};
            bool released{false};
        };

        void setKey(size_t scancode, bool down);
        void setMouseButton(size_t button, bool down);
        // Treat everything as released. Used when the window loses focus, otherwise keys held while alt-tabbing
        // would never see their release and stay stuck.
        void releaseAll();

        std::array<ButtonState, KeyCount> m_keys{};
        std::array<ButtonState, MouseButtonCount> m_mouseButtons{};

        glm::vec2 m_mousePosition{0.0f};
        glm::vec2 m_mouseDelta{0.0f};
        float m_mouseWheel{0.0f};

        ScopedBinding<SDL_Event> m_eventBinding{};

        // Keys (negative, positive)
        std::unordered_map<std::string, std::pair<Key, Key>> m_keyMap{};
    };
}
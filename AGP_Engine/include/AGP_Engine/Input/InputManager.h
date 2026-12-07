#pragma once

#include <array>
#include <cstdint>
#include <string>
#include <unordered_map>

#include <glm/vec2.hpp>

#include "AGP_Engine/Utility/Delegate.h"

union SDL_Event;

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

    // Values match SDL's SDL_GamepadButton enum
    enum class GamepadButton : uint8_t {

            South = 0,          // X
            East,               // O
            West,               // Square
            North,              // Triangle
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
            RightPaddle1,
            LeftPaddle1,
            RightPaddle2,
            LeftPaddle2,
            Touchpad,
            Misc2,
            Misc3,
            Misc4,
            Misc5,
            Misc6,
            MAX
        };
   ;

    // matches pretty much SDL's SDL_GamepadAxis
    enum class GamepadAxis : uint8_t {
        LeftX = 0,
        LeftY,
        RightX,
        RightY,
        LeftTrigger,
        RightTrigger,
        MAX
    };

    // SDL_JoystickID is a uint32_t in SDL3. Aliased here so the public header
    // stays free of SDL includes (matches the existing "union SDL_Event" trick).
    using GamepadID = uint32_t;

    // Keeps track of the keyboard, mouse and connected gamepads. The engine owns
    // one, used with Engine::GetInput().
    //
    // Each frame the engine calls beginFrame(), then the window feeds it every
    // event it polls, so by the time levels and components update, the state
    // below describes the frame that is about to be simulated:
    //
    //   isKeyDown          - held right now (use for movement)
    //   wasKeyPressed      - went down during this frame (one-shot actions; OS repeat ignored)
    //   wasKeyReleased     - went up during this frame
    //
    // Gamepad equivalents exist for every query. Buttons/axes are keyed by
    // GamepadID (the SDL instance ID). Use getFirstGamepadID() for the common
    // "any controller" case.
    class InputManager {



    public:
        // SDL scancode Buffer
        static constexpr size_t KeyCount = 512;
        static constexpr size_t MouseButtonCount = 8;
        static constexpr size_t GamepadButtonCount = static_cast<size_t>(AGPEngine::GamepadButton::MAX);
        static constexpr size_t GamepadAxisCount = static_cast<size_t>(GamepadAxis::MAX);

        InputManager() = default;

        // Bound to this, so it cannot be copied or moved
        InputManager(const InputManager&) = delete;
        InputManager& operator=(const InputManager&) = delete;
        InputManager(InputManager&&) = delete;
        InputManager& operator=(InputManager&&) = delete;

        // Starts listening to window events.
        void attach(Window& window);
        void detach();

        // Call once per frame, before the window polls its events: forgets last
        // frame's pressed/released states and mouse movement.
        void beginFrame();

        // Normally only called by the window through the binding made in attach()
        void handleEvent(const SDL_Event& event);

        [[nodiscard]] bool isKeyDown(AGPEngine::Key key) const;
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

        // In window pixels with the origin at the top left, the same space as
        // Camera2D::screenToWorld expects
        [[nodiscard]] const glm::vec2& getMousePosition() const { return m_mousePosition; }
        // Pixels moved since the last frame
        [[nodiscard]] const glm::vec2& getMouseDelta() const { return m_mouseDelta; }
        // Scroll amount this frame, positive when scrolling up/away from the user
        [[nodiscard]] float getMouseWheel() const { return m_mouseWheel; }

        // Gamepad
        [[nodiscard]] bool isGamepadButtonDown(GamepadID gamepad, GamepadButton button) const;
        [[nodiscard]] bool wasGamepadButtonPressed(GamepadID gamepad, GamepadButton button) const;
        [[nodiscard]] bool wasGamepadButtonReleased(GamepadID gamepad, GamepadButton button) const;

        // Sticks are in [-1, 1]; triggers are in [0, 1].
        [[nodiscard]] float getGamepadAxis(GamepadID gamepad, GamepadAxis axis) const;

        // Returns 0 (never a valid SDL instance ID) if no gamepad is connected.
        // Handy for single-controller games: getGamepadAxis(getFirstGamepadID(), GamepadAxis::LeftX)
        [[nodiscard]] GamepadID getFirstGamepadID() const;
        [[nodiscard]] size_t getGamepadCount() const { return m_gamepads.size(); }

    private:
        struct ButtonState {
            bool down{false};
            bool pressed{false};
            bool released{false};
        };

        struct GamepadState {
            std::array<ButtonState, GamepadButtonCount> buttons{};
            std::array<float, GamepadAxisCount> axes{};
        };

        void setKey(size_t scancode, bool down);
        void setMouseButton(size_t button, bool down);
        void setGamepadButton(GamepadID gamepad, GamepadButton button, bool down);
        void setGamepadAxis(GamepadID gamepad, GamepadAxis axis, float value);

        // Treat everything as released. Used when the window loses focus,
        // otherwise keys held while alt-tabbing would never see their release
        // and stay stuck.
        void releaseAll();

        std::array<ButtonState, KeyCount> m_keys{};
        std::array<ButtonState, MouseButtonCount> m_mouseButtons{};

        glm::vec2 m_mousePosition{0.0f};
        glm::vec2 m_mouseDelta{0.0f};
        float m_mouseWheel{0.0f};

        std::unordered_map<GamepadID, GamepadState> m_gamepads{};

        ScopedBinding<const SDL_Event&> m_eventBinding{};

        // Keys (negative, positive)
        std::unordered_map<std::string, std::pair<Key, Key>> m_keyMap{};
    };
}
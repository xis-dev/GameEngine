#include "AGP_Engine/Input/InputManager.h"

#include <SDL3/SDL.h>

#include "AGP_Engine/Core/Window.h"

namespace AGPEngine {

    // The Key enum mirrors SDL's scancodes so converting is just a cast.
    static_assert(static_cast<int>(Key::A) == SDL_SCANCODE_A);
    static_assert(static_cast<int>(Key::Z) == SDL_SCANCODE_Z);
    static_assert(static_cast<int>(Key::Num1) == SDL_SCANCODE_1);
    static_assert(static_cast<int>(Key::Num0) == SDL_SCANCODE_0);
    static_assert(static_cast<int>(Key::Enter) == SDL_SCANCODE_RETURN);
    static_assert(static_cast<int>(Key::Escape) == SDL_SCANCODE_ESCAPE);
    static_assert(static_cast<int>(Key::Backspace) == SDL_SCANCODE_BACKSPACE);
    static_assert(static_cast<int>(Key::Tab) == SDL_SCANCODE_TAB);
    static_assert(static_cast<int>(Key::Space) == SDL_SCANCODE_SPACE);
    static_assert(static_cast<int>(Key::F1) == SDL_SCANCODE_F1);
    static_assert(static_cast<int>(Key::F12) == SDL_SCANCODE_F12);
    static_assert(static_cast<int>(Key::Insert) == SDL_SCANCODE_INSERT);
    static_assert(static_cast<int>(Key::Home) == SDL_SCANCODE_HOME);
    static_assert(static_cast<int>(Key::PageUp) == SDL_SCANCODE_PAGEUP);
    static_assert(static_cast<int>(Key::Delete) == SDL_SCANCODE_DELETE);
    static_assert(static_cast<int>(Key::End) == SDL_SCANCODE_END);
    static_assert(static_cast<int>(Key::PageDown) == SDL_SCANCODE_PAGEDOWN);
    static_assert(static_cast<int>(Key::Right) == SDL_SCANCODE_RIGHT);
    static_assert(static_cast<int>(Key::Left) == SDL_SCANCODE_LEFT);
    static_assert(static_cast<int>(Key::Down) == SDL_SCANCODE_DOWN);
    static_assert(static_cast<int>(Key::Up) == SDL_SCANCODE_UP);
    static_assert(static_cast<int>(Key::LeftCtrl) == SDL_SCANCODE_LCTRL);
    static_assert(static_cast<int>(Key::LeftShift) == SDL_SCANCODE_LSHIFT);
    static_assert(static_cast<int>(Key::LeftAlt) == SDL_SCANCODE_LALT);
    static_assert(static_cast<int>(Key::RightCtrl) == SDL_SCANCODE_RCTRL);
    static_assert(static_cast<int>(Key::RightShift) == SDL_SCANCODE_RSHIFT);
    static_assert(static_cast<int>(Key::RightAlt) == SDL_SCANCODE_RALT);
    static_assert(static_cast<int>(MouseButton::Left) == SDL_BUTTON_LEFT);
    static_assert(static_cast<int>(MouseButton::Middle) == SDL_BUTTON_MIDDLE);
    static_assert(static_cast<int>(MouseButton::Right) == SDL_BUTTON_RIGHT);
    static_assert(static_cast<int>(MouseButton::X1) == SDL_BUTTON_X1);
    static_assert(static_cast<int>(MouseButton::X2) == SDL_BUTTON_X2);
    static_assert(InputManager::KeyCount >= SDL_SCANCODE_COUNT);

    // Gamepad enums mirror SDL's SDL_GamepadButton / SDL_GamepadAxis 1:1.
    static_assert(static_cast<int>(GamepadButton::South) == SDL_GAMEPAD_BUTTON_SOUTH);
    static_assert(static_cast<int>(GamepadButton::Touchpad) == SDL_GAMEPAD_BUTTON_TOUCHPAD);
    static_assert(static_cast<int>(GamepadButton::MAX) == SDL_GAMEPAD_BUTTON_COUNT);
    static_assert(static_cast<int>(GamepadAxis::LeftX) == SDL_GAMEPAD_AXIS_LEFTX);
    static_assert(static_cast<int>(GamepadAxis::RightTrigger) == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);
    static_assert(static_cast<int>(GamepadAxis::MAX) == SDL_GAMEPAD_AXIS_COUNT);

    void InputManager::attach(Window &window) {
        // Unbinds from the previous window, if there was already one
        m_eventBinding.unbind();
        m_eventBinding = window.OnEvent.bindScoped(this, &InputManager::handleEvent);
    }

    void InputManager::detach() {
        m_eventBinding.unbind();
        releaseAll();
    }

    void InputManager::beginFrame() {
        for (auto& key: m_keys) {
            key.pressed = false;
            key.released = false;
        }
        for (auto& button: m_mouseButtons) {
            button.pressed = false;
            button.released = false;
        }
        for (auto& [id, gamepad]: m_gamepads) {
            for (auto& button: gamepad.buttons) {
                button.pressed = false;
                button.released = false;
            }
        }
        m_mouseDelta = glm::vec2{0.0f};
        m_mouseWheel = 0.0f;
    }

    // Mouse events are reported in window coordinates, which are smaller than pixels on high DPI displays.
    // Everything else in the engine (the viewport, the camera) works in pixels so convert here.
    static float PixelScaleFor(SDL_WindowID windowID) {
        if (SDL_Window* window = SDL_GetWindowFromID(windowID)) {
            const float density = SDL_GetWindowPixelDensity(window);
            if (density > 0.0f) return density;
        }
        return 1.0f;
    }

    // SDL reports axes as Sint16. Sticks span [-32768, 32767] -> [-1, 1],
    // triggers span [0, 32767] -> [0, 1]. Dividing negatives by 32768 makes
    // the down-most stick value land exactly on -1.0.
    static float NormalizeGamepadAxis(Sint16 value)
    {

        float negativeScale =32768.0f;
        float positiveScale = 32767.0f;
        if (value < 0)
        {
            return value/negativeScale;
        } else
        {
        return value/positiveScale;
        }
    }

    void InputManager::handleEvent(const SDL_Event& event) {
        switch (event.type) {
            case SDL_EVENT_KEY_DOWN:
                // Ignore the OS repeating a held key
                if (!event.key.repeat) setKey(event.key.scancode, true);
                break;

            case SDL_EVENT_KEY_UP:
                setKey(event.key.scancode, false);
                break;

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                setMouseButton(event.button.button, true);
                break;

            case SDL_EVENT_MOUSE_BUTTON_UP:
                setMouseButton(event.button.button, false);
                break;

            case SDL_EVENT_MOUSE_MOTION: {
                const float scale = PixelScaleFor(event.motion.windowID);
                m_mousePosition = glm::vec2{event.motion.x, event.motion.y} * scale;
                m_mouseDelta += glm::vec2{event.motion.xrel, event.motion.yrel} * scale;
                break;
            }

            case SDL_EVENT_MOUSE_WHEEL:
                m_mouseWheel += event.wheel.y;
                break;

            case SDL_EVENT_WINDOW_FOCUS_LOST:
                releaseAll();
                break;






            case SDL_EVENT_GAMEPAD_ADDED:

                SDL_OpenGamepad(event.gdevice.which);
                m_gamepads.try_emplace(event.gdevice.which);
                break;

            case SDL_EVENT_GAMEPAD_REMOVED:
                // We just drop the state if the Controller is disconnected.
                m_gamepads.erase(event.gdevice.which);
                break;

            case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
                setGamepadButton(event.gbutton.which,
                                 static_cast<GamepadButton>(event.gbutton.button),
                                 true);
                break;

            case SDL_EVENT_GAMEPAD_BUTTON_UP:
                setGamepadButton(event.gbutton.which,
                                 static_cast<GamepadButton>(event.gbutton.button),
                                 false);
                break;

            case SDL_EVENT_GAMEPAD_AXIS_MOTION:
                setGamepadAxis(event.gaxis.which,
                               static_cast<GamepadAxis>(event.gaxis.axis),
                               NormalizeGamepadAxis(event.gaxis.value));
                break;

            default:
                break;
        }
    }

    void InputManager::setKey(size_t scancode, bool down) {
        if (scancode == 0 || scancode >= KeyCount) return;

        auto& key = m_keys[scancode];
        if (down && !key.down) {
            key.down = true;
            key.pressed = true;
        } else if (!down && key.down) {
            key.down = false;
            key.released = true;
        }
    }

    void InputManager::setMouseButton(size_t button, bool down) {
        if (button >= MouseButtonCount) return;

        auto& state = m_mouseButtons[button];
        if (down && !state.down) {
            state.down = true;
            state.pressed = true;
        } else if (!down && state.down) {
            state.down = false;
            state.released = true;
        }
    }

    void InputManager::setGamepadButton(GamepadID gamepad, GamepadButton button, bool down) {
        if (button >= GamepadButton::MAX) return;

        // Never create state from a stray button event: unknown pads are ignored.
        auto it = m_gamepads.find(gamepad);
        if (it == m_gamepads.end()) return;

        auto& state = it->second.buttons[static_cast<size_t>(button)];
        if (down && !state.down) {
            state.down = true;
            state.pressed = true;
        } else if (!down && state.down) {
            state.down = false;
            state.released = true;
        }
    }

    void InputManager::setGamepadAxis(GamepadID gamepad, GamepadAxis axis, float value) {
        if (axis >= GamepadAxis::MAX) return;

        auto it = m_gamepads.find(gamepad);
        if (it == m_gamepads.end()) return;

        it->second.axes[static_cast<size_t>(axis)] = value;
    }

    void InputManager::releaseAll() {
        for (auto& key: m_keys) {
            if (key.down) {
                key.down = false;
                key.released = true;
            }
        }
        for (auto& button: m_mouseButtons) {
            if (button.down) {
                button.down = false;
                button.released = true;
            }
        }
        for (auto& [id, gamepad]: m_gamepads) {
            for (auto& button: gamepad.buttons) {
                if (button.down) {
                    button.down = false;
                    button.released = true;
                }
            }

        }
    }

    bool InputManager::isKeyDown(Key key) const {
        const auto index = static_cast<size_t>(key);
        return index < KeyCount && m_keys[index].down;
    }

    bool InputManager::wasKeyPressed(Key key) const {
        const auto index = static_cast<size_t>(key);
        return index < KeyCount && m_keys[index].pressed;
    }

    bool InputManager::wasKeyReleased(Key key) const {
        const auto index = static_cast<size_t>(key);
        return index < KeyCount && m_keys[index].released;
    }

    void InputManager::addAxis(const std::string &name, Key negative, Key positive) {
        m_keyMap[name] = {negative, positive};
    }

    float InputManager::getAxis(Key negative, Key positive) const {
        return (isKeyDown(positive) ? 1.0f : 0.0f) - (isKeyDown(negative) ? 1.0f : 0.0f);
    }

    float InputManager::getAxis(const std::string &name) const {
        auto nameIt = m_keyMap.find(name);
        if (nameIt == m_keyMap.end()) {
            std::cerr << "AGP_ENGINE::INPUT_MANAGER: Axis name: " << name << " not found.\n";
            return 0.0f;
        }
        return getAxis(nameIt->second.first, nameIt->second.second);
    }

    bool InputManager::isMouseButtonDown(MouseButton button) const {
        const auto index = static_cast<size_t>(button);
        return index < MouseButtonCount && m_mouseButtons[index].down;
    }

    bool InputManager::wasMouseButtonPressed(MouseButton button) const {
        const auto index = static_cast<size_t>(button);
        return index < MouseButtonCount && m_mouseButtons[index].pressed;
    }

    bool InputManager::wasMouseButtonReleased(MouseButton button) const {
        const auto index = static_cast<size_t>(button);
        return index < MouseButtonCount && m_mouseButtons[index].released;
    }

    bool InputManager::isGamepadButtonDown(GamepadID gamepad, GamepadButton button) const {
        if (button >= GamepadButton::MAX) return false;
        auto it = m_gamepads.find(gamepad);
        if (it == m_gamepads.end()) return false;
        return it->second.buttons[static_cast<size_t>(button)].down;
    }

    bool InputManager::wasGamepadButtonPressed(GamepadID gamepad, GamepadButton button) const {
        if (button >= GamepadButton::MAX) return false;
        auto it = m_gamepads.find(gamepad);
        if (it == m_gamepads.end()) return false;
        return it->second.buttons[static_cast<size_t>(button)].pressed;
    }

    bool InputManager::wasGamepadButtonReleased(GamepadID gamepad, GamepadButton button) const {
        if (button >= GamepadButton::MAX) return false;
        auto it = m_gamepads.find(gamepad);
        if (it == m_gamepads.end()) return false;
        return it->second.buttons[static_cast<size_t>(button)].released;
    }

    float InputManager::getGamepadAxis(GamepadID gamepad, GamepadAxis axis) const {
        if (axis >= GamepadAxis::MAX) return 0.0f;
        auto it = m_gamepads.find(gamepad);
        if (it == m_gamepads.end()) return 0.0f;
        return it->second.axes[static_cast<size_t>(axis)];
    }

    GamepadID InputManager::getFirstGamepadID() const {
        if (m_gamepads.empty()) return 0;
        return m_gamepads.begin()->first;
    }
}
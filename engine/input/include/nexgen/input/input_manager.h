#ifndef NEXGEN_INPUT_INPUT_MANAGER_H
#define NEXGEN_INPUT_INPUT_MANAGER_H

#include "nexgen/core/math/vec2.h"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace nexgen {
namespace core {
namespace input {

enum class Key : int {
    Unknown = -1,
    Backspace = 8, Tab = 9, Enter = 13, Escape = 27, Space = 32,
    Left = 37, Up = 38, Right = 39, Down = 40,
    A = 65, B = 66, C = 67, D = 68, E = 69, W = 87, S = 83, X = 88, Y = 89, Z = 90,
    F1 = 112
};

enum class TouchPhase { Began, Moved, Ended, Cancelled };

struct Touch {
    int        id = 0;
    TouchPhase phase = TouchPhase::Began;
    math::Vec2 pos{0, 0};
    bool       justBegan = false; // edge: began on the current frame
};

// A raw input event coming from the platform layer (Android MotionEvent,
// keyboard, gamepad). The InputManager consumes these and exposes game-level
// "actions" so gameplay code is device-agnostic.
struct InputEvent {
    enum class Kind { Key, Touch, GamepadButton, GamepadAxis };
    Kind       kind = Kind::Key;
    Key        key = Key::Unknown;
    bool       down = false;        // Key/Gamepad: pressed vs released
    int        touchId = 0;
    TouchPhase phase = TouchPhase::Began;
    math::Vec2 pos{0, 0};
    int        gamepadId = 0;
    int        button = 0;
    float      axisValue = 0.0f;
};

class InputManager {
public:
    // Feed raw events from the platform.
    void onEvent(const InputEvent& e);

    // Remappable bindings (an action may map to several sources).
    void bindKey(const std::string& action, Key k);
    void bindTouch(const std::string& action, int touchIndex = 0);
    void bindGamepad(const std::string& action, int pad, int button);

    // Queryable state.
    bool isActionDown(const std::string& action) const;   // held this frame
    bool wasPressed(const std::string& action) const;     // edge: pressed this frame
    bool wasReleased(const std::string& action) const;    // edge: released this frame

    math::Vec2 pointer() const { return pointer_; }
    int        touchCount() const { return static_cast<int>(touches_.size()); }
    math::Vec2 touchPos(int index) const;

    // Gamepad (minimal, multi-pad capable).
    void  setGamepadButton(int pad, int button, bool down);
    void  setGamepadAxis(int pad, int axis, float value);
    float gamepadAxis(int pad, int axis) const;
    bool  isGamepadButtonDown(int pad, int button) const;

    // Roll per-frame edge sets; call once after all events of a frame are fed.
    void update();

private:
    std::unordered_map<std::string, std::vector<Key>>            keyBindings_;
    std::unordered_map<std::string, int>                        touchBindings_;
    std::unordered_map<std::string, std::pair<int, int>>        padBindings_;

    std::unordered_set<Key> held_;
    std::unordered_set<Key> pressed_;
    std::unordered_set<Key> released_;

    std::vector<Touch> touches_;
    math::Vec2        pointer_{0, 0};

    std::unordered_map<int, std::unordered_map<int, bool>>   padButtons_;
    std::unordered_map<int, std::unordered_map<int, float>>  padAxes_;
    std::unordered_set<long long> padPressed_;
    std::unordered_set<long long> padReleased_;
};

} // namespace input
} // namespace core
} // namespace nexgen

#endif // NEXGEN_INPUT_INPUT_MANAGER_H

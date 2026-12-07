#include "nexgen/input/input_manager.h"

#include <algorithm>

namespace nexgen {
namespace core {
namespace input {

namespace {
    long long padHash(int pad, int button) {
        return static_cast<long long>(pad) * 100000LL + button;
    }
} // namespace

void InputManager::onEvent(const InputEvent& e) {
    switch (e.kind) {
        case InputEvent::Kind::Key:
            if (e.key == Key::Unknown) return;
            if (e.down) {
                held_.insert(e.key);
                pressed_.insert(e.key);
            } else {
                held_.erase(e.key);
                released_.insert(e.key);
            }
            break;

        case InputEvent::Kind::Touch: {
            pointer_ = e.pos;
            auto it = std::find_if(touches_.begin(), touches_.end(),
                                   [&](const Touch& t) { return t.id == e.touchId; });
            if (e.phase == TouchPhase::Ended || e.phase == TouchPhase::Cancelled) {
                if (it != touches_.end()) touches_.erase(it);
            } else if (it != touches_.end()) {
                it->pos = e.pos;
                it->phase = e.phase;
            } else {
                Touch t;
                t.id = e.touchId;
                t.pos = e.pos;
                t.phase = e.phase;
                t.justBegan = (e.phase == TouchPhase::Began);
                touches_.push_back(t);
            }
            break;
        }

        case InputEvent::Kind::GamepadButton: {
            padButtons_[e.gamepadId][e.button] = e.down;
            const long long h = padHash(e.gamepadId, e.button);
            if (e.down) padPressed_.insert(h);
            else         padReleased_.insert(h);
            break;
        }

        case InputEvent::Kind::GamepadAxis:
            padAxes_[e.gamepadId][e.button] = e.axisValue;
            break;
    }
}

void InputManager::bindKey(const std::string& action, Key k) {
    keyBindings_[action].push_back(k);
}

void InputManager::bindTouch(const std::string& action, int touchIndex) {
    touchBindings_[action] = touchIndex;
}

void InputManager::bindGamepad(const std::string& action, int pad, int button) {
    padBindings_[action] = {pad, button};
}

bool InputManager::isActionDown(const std::string& action) const {
    auto kit = keyBindings_.find(action);
    if (kit != keyBindings_.end())
        for (Key k : kit->second)
            if (held_.count(k)) return true;

    auto tit = touchBindings_.find(action);
    if (tit != touchBindings_.end())
        if (static_cast<int>(touches_.size()) > tit->second) return true;

    auto pit = padBindings_.find(action);
    if (pit != padBindings_.end()) {
        auto pit2 = padButtons_.find(pit->second.first);
        if (pit2 != padButtons_.end()) {
            auto bit = pit2->second.find(pit->second.second);
            if (bit != pit2->second.end() && bit->second) return true;
        }
    }
    return false;
}

bool InputManager::wasPressed(const std::string& action) const {
    auto kit = keyBindings_.find(action);
    if (kit != keyBindings_.end())
        for (Key k : kit->second)
            if (pressed_.count(k)) return true;

    auto tit = touchBindings_.find(action);
    if (tit != touchBindings_.end()) {
        const int idx = tit->second;
        if (static_cast<int>(touches_.size()) > idx && touches_[idx].justBegan) return true;
    }

    auto pit = padBindings_.find(action);
    if (pit != padBindings_.end())
        if (padPressed_.count(padHash(pit->second.first, pit->second.second))) return true;

    return false;
}

bool InputManager::wasReleased(const std::string& action) const {
    auto kit = keyBindings_.find(action);
    if (kit != keyBindings_.end())
        for (Key k : kit->second)
            if (released_.count(k)) return true;

    auto pit = padBindings_.find(action);
    if (pit != padBindings_.end())
        if (padReleased_.count(padHash(pit->second.first, pit->second.second))) return true;

    return false;
}

math::Vec2 InputManager::touchPos(int index) const {
    if (index < 0 || index >= static_cast<int>(touches_.size())) return {0, 0};
    return touches_[index].pos;
}

void InputManager::setGamepadButton(int pad, int button, bool down) {
    padButtons_[pad][button] = down;
    const long long h = padHash(pad, button);
    if (down) padPressed_.insert(h);
    else       padReleased_.insert(h);
}

void InputManager::setGamepadAxis(int pad, int axis, float value) {
    padAxes_[pad][axis] = value;
}

float InputManager::gamepadAxis(int pad, int axis) const {
    auto it = padAxes_.find(pad);
    if (it == padAxes_.end()) return 0.0f;
    auto ait = it->second.find(axis);
    return ait == it->second.end() ? 0.0f : ait->second;
}

bool InputManager::isGamepadButtonDown(int pad, int button) const {
    auto it = padButtons_.find(pad);
    if (it == padButtons_.end()) return false;
    auto bit = it->second.find(button);
    return bit != it->second.end() && bit->second;
}

void InputManager::update() {
    pressed_.clear();
    released_.clear();
    padPressed_.clear();
    padReleased_.clear();
    for (auto& t : touches_)
        t.justBegan = false;
}

} // namespace input
} // namespace core
} // namespace nexgen

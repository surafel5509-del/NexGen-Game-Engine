#include "nexgen/input/input_manager.h"
#include "test_framework.h"

#include <cmath>
#include <string>

using namespace nexgen::core::input;

NEXGEN_TEST(input_key_action_states) {
    InputManager im;
    im.bindKey("Jump", Key::Space);

    im.onEvent({InputEvent::Kind::Key, Key::Space, true});
    NEXGEN_CHECK(im.isActionDown("Jump"));
    NEXGEN_CHECK(im.wasPressed("Jump"));

    im.update(); // edges roll
    NEXGEN_CHECK(im.isActionDown("Jump"));  // still held
    NEXGEN_CHECK(!im.wasPressed("Jump"));   // pressed-edge consumed

    im.onEvent({InputEvent::Kind::Key, Key::Space, false});
    NEXGEN_CHECK(!im.isActionDown("Jump"));
    NEXGEN_CHECK(im.wasReleased("Jump"));

    im.update();
    NEXGEN_CHECK(!im.wasReleased("Jump"));
}

NEXGEN_TEST(input_touch) {
    InputManager im;
    im.bindTouch("Tap", 0);

    im.onEvent({InputEvent::Kind::Touch, Key::Unknown, false, 0, TouchPhase::Began, {12, 34}});
    NEXGEN_CHECK_EQ(im.touchCount(), 1);
    NEXGEN_CHECK_EQ(im.touchPos(0).x, 12.0f);
    NEXGEN_CHECK_EQ(im.touchPos(0).y, 34.0f);
    NEXGEN_CHECK(im.isActionDown("Tap"));
    NEXGEN_CHECK(im.wasPressed("Tap"));

    im.update();
    NEXGEN_CHECK(!im.wasPressed("Tap"));

    im.onEvent({InputEvent::Kind::Touch, Key::Unknown, false, 0, TouchPhase::Ended, {12, 34}});
    NEXGEN_CHECK_EQ(im.touchCount(), 0);
    NEXGEN_CHECK(!im.isActionDown("Tap"));
}

NEXGEN_TEST(input_gamepad) {
    InputManager im;
    im.bindGamepad("Fire", 0, 1);

    im.setGamepadButton(0, 1, true);
    NEXGEN_CHECK(im.isActionDown("Fire"));
    NEXGEN_CHECK(im.wasPressed("Fire"));

    im.setGamepadAxis(0, 0, 0.75f);
    NEXGEN_CHECK(std::abs(im.gamepadAxis(0, 0) - 0.75f) < 1e-5f);

    im.update();
    NEXGEN_CHECK(!im.wasPressed("Fire"));

    im.setGamepadButton(0, 1, false);
    NEXGEN_CHECK(!im.isActionDown("Fire"));
}

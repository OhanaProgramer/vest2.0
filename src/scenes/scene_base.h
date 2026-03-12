#pragma once

#include <Arduino.h>

class DisplayDriver;

// ---------------------------------------------------------
// SECTION: Scene Contract
// ---------------------------------------------------------
// 📘 Teach-mode:
// Every scene follows the same lifecycle so SceneManager can
// switch scenes predictably.
class SceneBase {
public:
    virtual ~SceneBase() = default;

    // Human-readable debug name.
    virtual const char* name() const = 0;

    // Called once when scene becomes active.
    virtual void onEnter(DisplayDriver& display, uint32_t nowMs) {
        (void)display;
        (void)nowMs;
    }

    // Called repeatedly while scene is active.
    virtual void update(DisplayDriver& display, uint32_t nowMs) = 0;

    // Called once right before scene is replaced.
    virtual void onExit(DisplayDriver& display, uint32_t nowMs) {
        (void)display;
        (void)nowMs;
    }
};

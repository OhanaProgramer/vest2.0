#include "scenes/scene_blank.h"

#include "display/display_driver.h"

const char* SceneBlank::name() const {
    return "blank";
}

void SceneBlank::onEnter(DisplayDriver& display, uint32_t nowMs) {
    (void)nowMs;

    // Blank scene is used as a transition spacer in the playlist.
    display.clear();
    display.show();
}

void SceneBlank::update(DisplayDriver& display, uint32_t nowMs) {
    (void)display;
    (void)nowMs;
    // Intentionally idle: no animation during blank hold.
}

void SceneBlank::onExit(DisplayDriver& display, uint32_t nowMs) {
    (void)display;
    (void)nowMs;
}

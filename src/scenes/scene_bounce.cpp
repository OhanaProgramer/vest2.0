#include "scenes/scene_bounce.h"

#include <FastLED.h>

#include "config/app_config.h"
#include "display/display_driver.h"

namespace {

// ---------------------------------------------------------
// SECTION: Private Constants
// ---------------------------------------------------------
constexpr uint16_t kBounceStepMs = 60;

}  // namespace

const char* SceneBounce::name() const {
    return "bounce";
}

void SceneBounce::onEnter(DisplayDriver& display, uint32_t nowMs) {
    // ---------------------------------------------------------
    // SECTION: Scene-Local State Reset
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // Position and velocity belong to this scene because movement behavior
    // is part of this scene's visual identity.
    m_x = 0;
    m_y = 0;
    m_vx = 1;
    m_vy = 1;
    m_lastStepMs = nowMs;

    display.clear();
    display.setPixel(static_cast<uint8_t>(m_x), static_cast<uint8_t>(m_y), CRGB::Red);
    display.show();
}

void SceneBounce::update(DisplayDriver& display, uint32_t nowMs) {
    // ---------------------------------------------------------
    // SECTION: Non-Blocking Timing
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // We gate movement by elapsed time instead of delay(), so the app can
    // stay responsive while this scene animates.
    if (nowMs - m_lastStepMs < kBounceStepMs) {
        return;
    }

    m_lastStepMs = nowMs;
    m_x += m_vx;
    m_y += m_vy;

    if (m_x <= 0) {
        m_x = 0;
        m_vx = 1;
    } else if (m_x >= (AppConfig::kScreenWidth - 1)) {
        m_x = AppConfig::kScreenWidth - 1;
        m_vx = -1;
    }

    if (m_y <= 0) {
        m_y = 0;
        m_vy = 1;
    } else if (m_y >= (AppConfig::kScreenHeight - 1)) {
        m_y = AppConfig::kScreenHeight - 1;
        m_vy = -1;
    }

    display.clear();
    display.setPixel(static_cast<uint8_t>(m_x), static_cast<uint8_t>(m_y), CRGB::Red);
    display.show();
}

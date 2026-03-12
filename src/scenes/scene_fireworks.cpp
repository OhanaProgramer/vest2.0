#include "scenes/scene_fireworks.h"

#include <FastLED.h>

#include "config/app_config.h"
#include "display/display_driver.h"

namespace {

// ---------------------------------------------------------
// SECTION: Private Constants
// ---------------------------------------------------------
constexpr uint16_t kFrameIntervalMs = 70;
constexpr uint8_t kMaxBurstRadius = 6;

// ---------------------------------------------------------
// SECTION: Scene-Local Helpers
// ---------------------------------------------------------
// 📘 Teach-mode:
// Fireworks behavior stays in this scene: launch timing, burst state,
// and drawing style are all local so lower layers remain generic.
void setPixelChecked(DisplayDriver& display, int16_t x, int16_t y, const CRGB& color) {
    if (x < 0 || y < 0) {
        return;
    }

    if (x >= AppConfig::kScreenWidth || y >= AppConfig::kScreenHeight) {
        return;
    }

    display.setPixel(static_cast<uint8_t>(x), static_cast<uint8_t>(y), color);
}

void drawBurstRing(DisplayDriver& display, uint8_t cx, uint8_t cy, uint8_t radius, const CRGB& color) {
    if (radius == 0) {
        setPixelChecked(display, cx, cy, color);
        return;
    }

    // 8-direction ring points for a lightweight burst effect.
    setPixelChecked(display, cx + radius, cy, color);
    setPixelChecked(display, cx - radius, cy, color);
    setPixelChecked(display, cx, cy + radius, color);
    setPixelChecked(display, cx, cy - radius, color);

    setPixelChecked(display, cx + radius, cy + radius, color);
    setPixelChecked(display, cx - radius, cy + radius, color);
    setPixelChecked(display, cx + radius, cy - radius, color);
    setPixelChecked(display, cx - radius, cy - radius, color);
}

CRGB randomBurstColor() {
    const uint8_t hue = random8();
    return CHSV(hue, 220, 255);
}

}  // namespace

const char* SceneFireworks::name() const {
    return "fireworks";
}

void SceneFireworks::onEnter(DisplayDriver& display, uint32_t nowMs) {
    (void)display;

    m_burstActive = false;
    m_radius = 0;
    m_lastFrameMs = nowMs;
    m_nextBurstMs = nowMs;
}

void SceneFireworks::update(DisplayDriver& display, uint32_t nowMs) {
    if (nowMs - m_lastFrameMs < kFrameIntervalMs) {
        return;
    }

    m_lastFrameMs = nowMs;

    // ---------------------------------------------------------
    // SECTION: Burst State Machine
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // Non-blocking pattern:
    // - wait until m_nextBurstMs
    // - animate expanding ring by increasing radius each frame
    // - reset and schedule next launch
    if (!m_burstActive && nowMs >= m_nextBurstMs) {
        m_burstActive = true;
        m_radius = 0;
        m_centerX = random8(2, AppConfig::kScreenWidth - 2);
        m_centerY = random8(2, AppConfig::kScreenHeight - 2);
        m_burstColor = randomBurstColor();
    }

    display.clear();

    if (m_burstActive) {
        const uint8_t fade = static_cast<uint8_t>(255U - ((m_radius * 160U) / kMaxBurstRadius));
        const CRGB burstColor = m_burstColor.nscale8_video(fade);

        drawBurstRing(display, m_centerX, m_centerY, m_radius, burstColor);
        setPixelChecked(display, m_centerX, m_centerY, CRGB::White);

        if (m_radius >= kMaxBurstRadius) {
            m_burstActive = false;
            m_nextBurstMs = nowMs + 180U;
        } else {
            ++m_radius;
        }
    }

    display.show();
}

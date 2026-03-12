#include "scenes/scene_heart.h"

#include <FastLED.h>

#include "config/app_config.h"
#include "display/display_driver.h"

namespace {

// ---------------------------------------------------------
// SECTION: Custom Scene Variables
// ---------------------------------------------------------
// 📘 Teach-mode:
// These are the easiest knobs to change while learning.
//
// kVelocityChangeMs:
//   how often the scene is allowed to pick a new drift direction
//   and speed
//
// kMinStep / kMaxStep:
//   the random step size range used for each axis
//
// Wrapping behavior:
//   when the heart moves fully past one edge,
//   it re-enters from the opposite side.
constexpr uint16_t kFrameIntervalMs = 40;
constexpr uint16_t kMoveIntervalMs = 140;
constexpr uint16_t kVelocityChangeMs = 2200;
constexpr int8_t kMinStep = -1;
constexpr int8_t kMaxStep = 1;

// ---------------------------------------------------------
// SECTION: Heart Shape
// ---------------------------------------------------------
// 📘 Teach-mode:
// Large, simple shape for distance visibility.
constexpr uint8_t kHeartWidth = 11;
constexpr uint8_t kHeartHeight = 9;

constexpr uint8_t kHeartBitmap[kHeartHeight][kHeartWidth] = {
    {0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0},
    {1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 1, 1, 1, 1, 1, 1, 1, 0, 0},
    {0, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0},
    {0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
};

void drawHeart(DisplayDriver& display, uint8_t originX, uint8_t originY, const CRGB& color) {
    for (uint8_t y = 0; y < kHeartHeight; ++y) {
        for (uint8_t x = 0; x < kHeartWidth; ++x) {
            if (kHeartBitmap[y][x] == 0) {
                continue;
            }

            display.setPixel(static_cast<uint8_t>(originX + x),
                             static_cast<uint8_t>(originY + y),
                             color);
        }
    }
}

void wrapHeartPosition(int16_t& originX, int16_t& originY) {
    // -----------------------------------------------------
    // SECTION: Wrap Rules
    // -----------------------------------------------------
    // 📘 Teach-mode:
    // The heart drifts freely on both axes.
    // When it moves fully past one edge,
    // it re-enters from the opposite side.
    if (originX >= static_cast<int16_t>(AppConfig::kScreenWidth)) {
        originX = -static_cast<int16_t>(kHeartWidth);
    }
    else if (originX + static_cast<int16_t>(kHeartWidth) < 0) {
        originX = static_cast<int16_t>(AppConfig::kScreenWidth);
    }

    if (originY >= static_cast<int16_t>(AppConfig::kScreenHeight)) {
        originY = -static_cast<int16_t>(kHeartHeight);
    }
    else if (originY + static_cast<int16_t>(kHeartHeight) < 0) {
        originY = static_cast<int16_t>(AppConfig::kScreenHeight);
    }
}

int8_t randomStep() {
    // -----------------------------------------------------
    // SECTION: Random Drift Helper
    // -----------------------------------------------------
    // 📘 Teach-mode:
    // random(min, maxExclusive) uses an exclusive upper bound.
    // So to allow -1, 0, and +1 we ask for (-1, 2).
    return static_cast<int8_t>(random(kMinStep, kMaxStep + 1));
}

void chooseRandomVelocity(int8_t& velocityX, int8_t& velocityY) {
    // -----------------------------------------------------
    // SECTION: Random Velocity Selection
    // -----------------------------------------------------
    // 📘 Teach-mode:
    // We allow occasional pauses or slow drift, but avoid
    // the completely static case where both axes become zero.
    do {
        velocityX = randomStep();
        velocityY = randomStep();
    } while (velocityX == 0 && velocityY == 0);
}

}  // namespace

const char* SceneHeart::name() const {
    return "heart";
}

void SceneHeart::onEnter(DisplayDriver& display, uint32_t nowMs) {
    (void)display;

    // 📘 Teach-mode:
    // Reset both timing markers when the scene starts.
    m_lastFrameMs = nowMs;
    m_lastMoveMs = nowMs;
    m_lastVelocityChangeMs = nowMs;

    // Start near the center on entry.
    m_originX = static_cast<int16_t>((AppConfig::kScreenWidth - kHeartWidth) / 2);
    m_originY = static_cast<int16_t>((AppConfig::kScreenHeight - kHeartHeight) / 2);

    // Pick a starting drift so the scene does not always begin
    // with the same motion pattern.
    chooseRandomVelocity(m_velocityX, m_velocityY);
}

void SceneHeart::update(DisplayDriver& display, uint32_t nowMs) {
    if (nowMs - m_lastFrameMs < kFrameIntervalMs) {
        return;
    }

    m_lastFrameMs = nowMs;

    // ---------------------------------------------------------
    // SECTION: Occasional Velocity Refresh
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // The heart keeps its current drift for a while, then picks
    // a new direction and speed. This feels more organic than
    // changing every frame.
    if (nowMs - m_lastVelocityChangeMs >= kVelocityChangeMs) {
        m_lastVelocityChangeMs = nowMs;
        chooseRandomVelocity(m_velocityX, m_velocityY);
    }

    // ---------------------------------------------------------
    // SECTION: Movement Timing
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // Drawing can happen every frame, but movement can happen
    // at a slower rate. This makes motion easier to tune.
    if (nowMs - m_lastMoveMs >= kMoveIntervalMs) {
        m_lastMoveMs = nowMs;

        // -------------------------------------------------
        // SECTION: Free Drift Motion
        // -------------------------------------------------
        // The heart progresses using the current randomized
        // velocity, then wraps.
        m_originX = static_cast<int16_t>(m_originX + m_velocityX);
        m_originY = static_cast<int16_t>(m_originY + m_velocityY);
        wrapHeartPosition(m_originX, m_originY);
    }

    // ---------------------------------------------------------
    // SECTION: Gentle Pulse Color
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // sin8() gives a smooth 0..255 waveform. We constrain it into a
    // practical brightness window so the heart never disappears.
    const uint8_t wave = sin8(static_cast<uint8_t>(nowMs / 8U));
    const uint8_t redLevel = static_cast<uint8_t>(96U + ((static_cast<uint16_t>(wave) * 120U) / 255U));
    const CRGB heartColor(redLevel, 0, 0);

    display.clear();
    drawHeart(display,
              static_cast<uint8_t>(m_originX),
              static_cast<uint8_t>(m_originY),
              heartColor);
    display.show();
}

void SceneHeart::onExit(DisplayDriver& display, uint32_t nowMs) {
    (void)display;
    (void)nowMs;

    // Nothing to clean up yet.
}

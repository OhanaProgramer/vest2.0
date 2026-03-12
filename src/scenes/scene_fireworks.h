#pragma once

#include <FastLED.h>

#include "scenes/scene_base.h"

class SceneFireworks : public SceneBase {
public:
    const char* name() const override;
    void onEnter(DisplayDriver& display, uint32_t nowMs) override;
    void update(DisplayDriver& display, uint32_t nowMs) override;

private:
    bool m_burstActive = false;
    uint8_t m_centerX = 0;
    uint8_t m_centerY = 0;
    uint8_t m_radius = 0;
    CRGB m_burstColor = CRGB::White;

    uint32_t m_lastFrameMs = 0;
    uint32_t m_nextBurstMs = 0;
};

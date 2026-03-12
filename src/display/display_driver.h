#pragma once

#include <Arduino.h>
#include <FastLED.h>

// ---------------------------------------------------------
// SECTION: Display Driver Role
// ---------------------------------------------------------
// 📘 Teach-mode:
// DisplayDriver owns FastLED panel buffers and panel I/O lifecycle.
//
// Responsibilities:
// - initialize FastLED controllers
// - clear/fill/show the physical panels
// - accept screen-space pixels and delegate mapping to PanelMap
//
// Non-responsibilities:
// - it does NOT perform mapping math directly
// - it does NOT own scene logic
class DisplayDriver {
public:
    void begin();
    void clear();
    void fill(const CRGB& color);

    // Writes one pixel in virtual screen coordinates (32x16).
    void setPixel(uint8_t x, uint8_t y, const CRGB& color);

    void show();

    uint8_t width() const;
    uint8_t height() const;
};

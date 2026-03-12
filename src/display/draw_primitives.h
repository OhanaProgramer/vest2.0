#pragma once

#include <Arduino.h>
#include <FastLED.h>

class DisplayDriver;

namespace DrawPrimitives {

// ---------------------------------------------------------
// SECTION: Screen-Space Drawing API
// ---------------------------------------------------------
// 📘 Teach-mode:
// Primitives operate in virtual screen coordinates only.
// They rely on DisplayDriver + PanelMap for hardware translation.
void drawPixel(DisplayDriver& display, uint8_t x, uint8_t y, const CRGB& color);
void drawRect(DisplayDriver& display, uint8_t x, uint8_t y, uint8_t w, uint8_t h, const CRGB& color);

}  // namespace DrawPrimitives

#pragma once

#include <Arduino.h>

namespace PanelMap {

// ---------------------------------------------------------
// SECTION: Panel Identity
// ---------------------------------------------------------
// 📘 Teach-mode:
// A screen-space pixel (x,y) belongs to exactly one panel.
// - Top panel owns screen rows 0..7.
// - Bottom panel owns screen rows 8..15.
//
// This enum reports which panel owns the pixel.
enum class PanelId : uint8_t {
    Top = 0,
    Bottom = 1,
};

// ---------------------------------------------------------
// SECTION: Public Mapping Contract
// ---------------------------------------------------------
// 📘 Teach-mode:
// This is the only function callers need for screen->hardware mapping.
//
// INPUTS:
// - x, y: screen-space coordinates in the virtual 32x16 display.
//
// OUTPUTS (by reference):
// - panel: which physical panel owns the pixel (Top/Bottom).
// - panelIndex: raw FastLED index into that panel's 256-LED buffer.
//
// RETURN:
// - true: mapping succeeded.
// - false: (x,y) was out of screen bounds.
bool mapScreenToPanelIndex(uint8_t x, uint8_t y, PanelId& panel, uint16_t& panelIndex);

}  // namespace PanelMap

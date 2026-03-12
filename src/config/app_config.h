#pragma once

#include <Arduino.h>
#include <FastLED.h>

namespace AppConfig {

// ---------------------------------------------------------
// SECTION: Virtual Screen
// ---------------------------------------------------------
constexpr uint8_t kScreenWidth = 32;
constexpr uint8_t kScreenHeight = 16;

// ---------------------------------------------------------
// SECTION: Panel Logical Coordinates (per panel)
// ---------------------------------------------------------
constexpr uint8_t kPanelLogicalWidth = 32;
constexpr uint8_t kPanelLogicalHeight = 8;

// ---------------------------------------------------------
// SECTION: Native Panel Matrix Model
// ---------------------------------------------------------
// 📘 Teach-mode:
// Mapping code models each panel's underlying LED wiring as 8x32.
constexpr uint8_t kPanelNativeWidth = 8;
constexpr uint8_t kPanelNativeHeight = 32;

constexpr uint16_t kPanelLedCount = 256;

// ---------------------------------------------------------
// SECTION: Wiring
// ---------------------------------------------------------
// Confirmed working assignment after GPIO input swap on panels:
// - panelTop is driven by GPIO 27
// - panelBottom is driven by GPIO 12
constexpr uint8_t kPanelTopDataPin = 27;
constexpr uint8_t kPanelBottomDataPin = 12;

// ---------------------------------------------------------
// SECTION: FastLED Defaults
// ---------------------------------------------------------
constexpr uint8_t kDefaultBrightness = 24;
constexpr EOrder kColorOrder = GRB;

// ---------------------------------------------------------
// SECTION: App Timing
// ---------------------------------------------------------
// Keep timing values as uint32_t for millis() arithmetic safety.
constexpr uint32_t kSceneSwitchMs = 8000;

// ---------------------------------------------------------
// SECTION: Sanity Checks
// ---------------------------------------------------------
static_assert(kPanelLogicalWidth == kScreenWidth,
              "Each panel spans full screen width in V1.");
static_assert((kPanelLogicalHeight * 2U) == kScreenHeight,
              "Two 32x8 panels form the 32x16 virtual screen.");
static_assert(static_cast<uint16_t>(kPanelNativeWidth) *
                      static_cast<uint16_t>(kPanelNativeHeight) ==
                  kPanelLedCount,
              "Native matrix dimensions must match LED count.");

}  // namespace AppConfig

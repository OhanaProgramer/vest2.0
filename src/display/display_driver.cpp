#include "display/display_driver.h"

#include "config/app_config.h"
#include "display/panel_map.h"

namespace {

// ---------------------------------------------------------
// SECTION: Physical Panel Buffers
// ---------------------------------------------------------
// 📘 Teach-mode:
// The names panelTop/panelBottom are intentionally explicit because
// higher-level code reasons in top/bottom ownership.
CRGB panelTop[AppConfig::kPanelLedCount];
CRGB panelBottom[AppConfig::kPanelLedCount];

}  // namespace

void DisplayDriver::begin() {
    // ---------------------------------------------------------
    // SECTION: FastLED Controller Registration
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // Each panel has its own data pin and dedicated CRGB buffer.
    // Confirmed working pin assignment (after physical GPIO swap):
    // - panelTop    <- GPIO 27
    // - panelBottom <- GPIO 12
    // Mapping from screen-space into these buffers is done later by PanelMap.
    FastLED.addLeds<WS2812B, AppConfig::kPanelTopDataPin, AppConfig::kColorOrder>(
        panelTop, AppConfig::kPanelLedCount);
    FastLED.addLeds<WS2812B, AppConfig::kPanelBottomDataPin, AppConfig::kColorOrder>(
        panelBottom, AppConfig::kPanelLedCount);

    FastLED.setBrightness(AppConfig::kDefaultBrightness);

    clear();
    show();
}

void DisplayDriver::clear() {
    fill(CRGB::Black);
}

void DisplayDriver::fill(const CRGB& color) {
    fill_solid(panelTop, AppConfig::kPanelLedCount, color);
    fill_solid(panelBottom, AppConfig::kPanelLedCount, color);
}

void DisplayDriver::setPixel(uint8_t x, uint8_t y, const CRGB& color) {
    // ---------------------------------------------------------
    // SECTION: Screen Pixel Write Path
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // This function is intentionally short and policy-free:
    // 1) ask PanelMap where this screen pixel belongs
    // 2) write into the resolved panel buffer index
    PanelMap::PanelId panel = PanelMap::PanelId::Top;
    uint16_t panelIndex = 0;

    if (!PanelMap::mapScreenToPanelIndex(x, y, panel, panelIndex)) {
        return;
    }

    if (panel == PanelMap::PanelId::Top) {
        panelTop[panelIndex] = color;
        return;
    }

    panelBottom[panelIndex] = color;
}

void DisplayDriver::show() {
    FastLED.show();
}

uint8_t DisplayDriver::width() const {
    return AppConfig::kScreenWidth;
}

uint8_t DisplayDriver::height() const {
    return AppConfig::kScreenHeight;
}

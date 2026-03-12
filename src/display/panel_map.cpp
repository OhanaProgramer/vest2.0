#include "display/panel_map.h"

#include "config/app_config.h"

namespace {

// ---------------------------------------------------------
// SECTION: Native Matrix -> Raw LED Index
// ---------------------------------------------------------
// 📘 Teach-mode:
// Native panel memory is modeled as an 8x32 serpentine matrix.
// - Even native rows increment left->right.
// - Odd native rows increment right->left.
//
// This function has no screen/panel awareness; it only maps native
// coordinates into a linear index for a single panel buffer.
uint16_t mapNativeSerpentine(uint8_t rawX, uint8_t rawY) {
    const uint16_t rowStart = static_cast<uint16_t>(rawY) * AppConfig::kPanelNativeWidth;

    if ((rawY & 1U) == 0U) {
        return rowStart + rawX;
    }

    return rowStart + ((AppConfig::kPanelNativeWidth - 1U) - rawX);
}

// ---------------------------------------------------------
// SECTION: Screen Routing (32x16 -> panel + panel-local y)
// ---------------------------------------------------------
// 📘 Teach-mode:
// The virtual screen is 32x16 and split horizontally:
// - y 0..7   -> Top panel
// - y 8..15  -> Bottom panel
//
// panelX remains x (0..31).
// panelY is remapped into panel-local range (0..7).
//
// Note:
// GPIO assignment changes do NOT affect this routing logic.
// Routing is based only on logical screen ownership by y-range.
bool mapScreenToPanelLocal(uint8_t x, uint8_t y, PanelMap::PanelId& panel, uint8_t& panelX, uint8_t& panelY) {
    if (x >= AppConfig::kScreenWidth || y >= AppConfig::kScreenHeight) {
        return false;
    }

    panelX = x;

    if (y < AppConfig::kPanelLogicalHeight) {
        panel = PanelMap::PanelId::Top;
        panelY = y;
    } else {
        panel = PanelMap::PanelId::Bottom;
        panelY = static_cast<uint8_t>(y - AppConfig::kPanelLogicalHeight);
    }

    return true;
}

// ---------------------------------------------------------
// SECTION: Panel-Local (32x8) -> Native (8x32)
// ---------------------------------------------------------
// 📘 Teach-mode:
// Hardware validation established this transform for BOTH panels,
// because top and bottom are physically aligned the same way.
//
// Given panel-local coordinates:
// - panelX in [0..31]
// - panelY in [0..7]
//
// convert into native coordinates:
// - rawX = 7 - panelY
// - rawY = 31 - panelX
//
// If future hardware tests prove a different orientation, edit this
// function only.
//
// Proven with current working corner/seam markers:
// R=(0,0), G=(31,0), Y=(0,7), P=(0,8), B=(0,15), W=(31,15).
bool mapPanelLogicalToNative(PanelMap::PanelId panel,
                             uint8_t panelX,
                             uint8_t panelY,
                             uint8_t& rawX,
                             uint8_t& rawY) {
    (void)panel;  // Both panels currently share the same validated orientation.

    if (panelX >= AppConfig::kPanelLogicalWidth || panelY >= AppConfig::kPanelLogicalHeight) {
        return false;
    }

    rawX = static_cast<uint8_t>((AppConfig::kPanelNativeWidth - 1U) - panelY);
    rawY = static_cast<uint8_t>((AppConfig::kPanelNativeHeight - 1U) - panelX);

    if (rawX >= AppConfig::kPanelNativeWidth || rawY >= AppConfig::kPanelNativeHeight) {
        return false;
    }

    return true;
}

}  // namespace

namespace PanelMap {

// ---------------------------------------------------------
// SECTION: Public Mapping Pipeline
// ---------------------------------------------------------
// 📘 Teach-mode:
// This is the end-to-end mapping path used by DisplayDriver:
// 1) screen (x,y) -> panel + panel-local (x,y)
// 2) panel-local   -> native raw (x,y)
// 3) native raw    -> serpentine LED index
bool mapScreenToPanelIndex(uint8_t x, uint8_t y, PanelId& panel, uint16_t& panelIndex) {
    uint8_t panelX = 0;
    uint8_t panelY = 0;
    if (!mapScreenToPanelLocal(x, y, panel, panelX, panelY)) {
        return false;
    }

    uint8_t rawX = 0;
    uint8_t rawY = 0;
    if (!mapPanelLogicalToNative(panel, panelX, panelY, rawX, rawY)) {
        return false;
    }

    panelIndex = mapNativeSerpentine(rawX, rawY);
    return panelIndex < AppConfig::kPanelLedCount;
}

}  // namespace PanelMap

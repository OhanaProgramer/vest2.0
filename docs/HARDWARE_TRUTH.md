# HARDWARE TRUTH (PROVEN FACTS)

## Board and LED type
- Board target: `adafruit_feather_esp32_v2`
- LED type: WS2812B
- Color order: GRB
- Per-panel LED count: 256

## Panel pins
- `panelTop` data pin: `27`
- `panelBottom` data pin: `12`
- This assignment is confirmed working after swapping which GPIO input feeds each physical panel.

## Logical screen ownership
- Virtual screen size: `32 x 16`
- Panel logical size: `32 x 8` each
- Ownership split:
  - `panelTop` owns rows `y=0..7`
  - `panelBottom` owns rows `y=8..15`

## Native mapping model currently used
- Native matrix model per panel: `8 x 32` serpentine
- Current validated panel-local -> native transform (both panels):
  - `rawX = 7 - panelY`
  - `rawY = 31 - panelX`
- Validation markers observed in working state:
  - red `(0,0)`, green `(31,0)`, orange `(0,7)`, purple `(0,8)`, blue `(0,15)`, white `(31,15)`

## Confirmed implementation location
- All mapping behavior is centralized in: `src/display/panel_map.cpp`

## Unknowns (explicitly not treated as facts)
- Whether future physical remounting or rewiring will require a different transform.
- Any panel-specific transform divergence (currently both panels use the same transform because alignment is matched).

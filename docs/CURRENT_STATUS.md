# CURRENT STATUS

## Architecture snapshot
- Project uses a layered display path:
  - scene/caller -> draw_primitives -> display_driver -> panel_map -> raw panel buffers
- `DisplayDriver` owns FastLED controllers and panel buffers (`panelTop`, `panelBottom`).
- `PanelMap` owns all coordinate transforms from screen-space to panel raw LED index.
- Main startup currently uses `SceneCornerTest` only (intentional learning/safety mode).

## What is working
- PlatformIO build succeeds for `adafruit_feather_esp32_v2` with Arduino + FastLED.
- Virtual screen is treated as `32x16`.
- Top/bottom ownership split is implemented:
  - top panel: `y=0..7`
  - bottom panel: `y=8..15`
- Display alignment is now confirmed correct after fixing GPIO-to-panel assignment by swapping panel data inputs.
- Current working GPIO assignment:
  - `panelTop` -> GPIO `27`
  - `panelBottom` -> GPIO `12`
- Mapping math is isolated to `src/display/panel_map.cpp`.

## What is not yet fully verified on hardware
- Motion behavior across the full 32x16 area under bounce animation.
- Future remount/rewire changes may require re-validating transform assumptions.

## Safest scene/test to run now
- `SceneCornerTest` is safest because it lights deterministic corners and panel-boundary markers.

## Known-good entry point
- `src/main.cpp` in current form (single-scene startup with corner test).

## Recommended immediate next test
- Run `SceneBounce` briefly to confirm motion direction and wall bounces match expected screen-space behavior now that corner/seam mapping is validated.

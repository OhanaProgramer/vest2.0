# EXECUTION PLAN (CONTINUITY FILE)

## Current objective
Stabilize and understand display mapping first, before adding features.

## Steps completed
- Isolated mapping pipeline in `src/display/panel_map.cpp` with explicit staged helpers.
- Added bounds checks and traceable transform comments for each mapping stage.
- Kept mapping math out of `DisplayDriver`.
- Added teach-mode comments to display path files and config.
- Added durable docs in `docs/` for status, hardware facts, and mapping notes.
- Verified project still builds with PlatformIO target config.
- Confirmed working hardware state after swapping GPIO panel inputs.
- Standardized project references to current working pin map:
  - `panelTop` -> GPIO `27`
  - `panelBottom` -> GPIO `12`

## Steps remaining
- Validate bounce/motion behavior now that corners and seam markers are confirmed.
- If motion reveals orientation mismatch, adjust only panel transform helper in `panel_map.cpp`.
- Re-run corner + seam markers after any transform edit.

## Safest next debugging step
Run `SceneBounce` and verify:
- movement follows expected screen direction
- wall collisions occur at x=0, x=31, y=0, y=15
- no seam discontinuity crossing y=7 to y=8

## First files to inspect next session
1. `src/display/panel_map.h`
2. `src/display/panel_map.cpp`
3. `src/display/display_driver.cpp`
4. `docs/HARDWARE_TRUTH.md`
5. `docs/DISPLAY_MAPPING_NOTES.md`

## What not to change casually
- Do not spread mapping math into scenes or draw primitives.
- Do not rename panel ownership semantics (`panelTop`, `panelBottom`) without hardware reason.
- Do not add new subsystems (BLE/Wi-Fi/storage/OTA) until mapping is stable and documented.

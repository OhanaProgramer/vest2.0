# DISPLAY MAPPING NOTES

## Why mapping is tricky
The app draws in a friendly virtual screen (`32x16`), but hardware stores LEDs in two separate linear arrays. Also, each panel's physical wiring order is not simple row-major screen order.

If mapping is wrong, symptoms include:
- corners appearing in the wrong place
- mirrored or rotated motion
- top/bottom content swapped

## Mapping pipeline (plain language)
1. Take screen coordinate `(x,y)`.
2. Decide panel ownership by `y`:
   - `0..7` -> top panel
   - `8..15` -> bottom panel (with local `panelY = y - 8`)
3. Convert panel-local `(panelX,panelY)` to native `(rawX,rawY)` using validated rotation/flip transform.
4. Convert native `(rawX,rawY)` to one linear LED index using serpentine rules.

## ASCII orientation sketch
```text
Virtual screen (32x16)

 y=0    +--------------------------------+
        |            panelTop            |
 y=7    +--------------------------------+
 y=8    +--------------------------------+
        |          panelBottom           |
 y=15   +--------------------------------+
         x=0                          x=31
```

## Current transform in code
In `panel_map.cpp`, both panels currently use:
- `rawX = 7 - panelY`
- `rawY = 31 - panelX`

Then native serpentine indexing is applied over an `8x32` model.

## Confirmed working GPIO-to-panel assignment
- `panelTop` is driven by GPIO `27`
- `panelBottom` is driven by GPIO `12`
- This was the practical fix that resolved panel routing consistency (data inputs were swapped).

## Practical test method
1. Run corner test scene.
2. Verify logical corners are physically correct.
3. Verify panel split markers around rows `y=7` and `y=8`.
4. If wrong, only edit panel transform helper in `panel_map.cpp`; do not scatter mapping math into scenes or driver.
5. After corner/seam pass, run bounce scene to validate dynamic motion across both panels.

# Physical PS Vita test checklist

Record the following for each test run:

- Vita model: OLED PCH-1000 / Slim PCH-2000 / PS TV
- Firmware and homebrew environment:
- VitaSDK version used to build:
- vitaGL package/version:
- VPK commit SHA:
- Whether the decrypted `libshacccg.suprx` runtime module is installed:

## Confirmed on build 01.09 — 2026-12-31

- [x] FVT1 terrain loader: 29,025 vertices, 172,032 indices, 57,344 triangles.
- [x] FTX1 terrain texture loader: 293 × 512 RGBA8 uploaded successfully.
- [x] Textured Oakvale terrain visible in 3D on physical hardware.

## Confirmed on build 01.10 — 2026-12-31

- [x] Controller-driven inspection camera works on the physical Vita.
- [x] Left stick pans; right stick orbits and pitches.
- [x] L2/R2 zoom; D-pad up/down adjusts focus height; Triangle resets.

## Confirmed on build 01.11 — 2026-12-31

- [x] Rock FVT1 loader: 186 vertices, 684 indices, 228 triangles.
- [x] Rock FTX1 texture: 512 × 512 RGBA8.
- [x] Textured terrain and rock appear together on the physical Vita.

## Confirmed on build 01.12 — 2026-12-31

- [x] VPK installs and launches with terrain, rock and bench files present.
- [x] Terrain and original 293 × 512 texture remain visible.
- [x] Rock remains visible at its original Oakvale position.
- [x] Bench FVT1 loader: 749 vertices, 2,028 indices, 676 triangles.
- [x] Bench FTX1 texture: 512 × 256 RGBA8.
- [x] Bench appears at its original Oakvale position.
- [x] Square focuses the camera on the rock; Circle focuses on the bench; Triangle restores the map view.
- [x] Left/right sticks, L2/R2 and D-pad controls still work.
- [x] Three-object scene tested on physical hardware; user confirmed the bench is visible.

## Build 01.13 — data-driven scene table

- [ ] VPK installs and launches with the three scene entries loaded by the generic loop.
- [ ] Terrain, rock and bench remain visible in their original positions.
- [ ] Square focuses the rock; Circle focuses the bench; Triangle restores the map view.
- [ ] No major stutter, crash or texture loss.

## Results

Add date, device and observed results here. Do not mark the hardware stage complete based only on Vita3K or a host build.

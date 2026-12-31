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

## Additional static object — build 01.12

- [ ] VPK installs and launches with terrain, rock and bench files present.
- [ ] Terrain and original 293 × 512 texture remain visible.
- [ ] Rock remains visible at its original Oakvale position.
- [ ] Bench FVT1 loader: 749 vertices, 2,028 indices, 676 triangles.
- [ ] Bench FTX1 texture: 512 × 256 RGBA8.
- [ ] Bench appears at its original Oakvale position.
- [ ] Square focuses the camera on the rock; Circle focuses on the bench; Triangle restores the map view.
- [ ] Left/right sticks, L2/R2 and D-pad controls still work.
- [ ] No major stutter, crash or texture loss in the three-object scene.

## Results

Add date, device and observed results here. Do not mark the hardware stage complete based only on Vita3K or a host build.

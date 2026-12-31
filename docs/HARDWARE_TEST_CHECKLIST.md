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

## Additional static object — build 01.11

- [ ] VPK installs and launches with terrain + rock files present.
- [ ] Terrain and original 293 × 512 texture remain visible.
- [ ] Rock FVT1 loader: 186 vertices, 684 indices, 228 triangles.
- [ ] Rock FTX1 texture loader: 512 × 512 RGBA8.
- [ ] Rock appears at its original Oakvale position, resting on the terrain.
- [ ] Square focuses the camera on the rock; Triangle restores the map view.
- [ ] Camera controls still work and the scene remains stable.

## Results

Add date, device and observed results here. Do not mark the hardware stage complete based only on Vita3K or a host build.

# Physical PS Vita test checklist

Record the following for each test run:

- Vita model: OLED PCH-1000 / Slim PCH-2000 / PS TV
- Firmware and homebrew environment:
- VitaSDK version used to build:
- vitaGL package/version:
- VPK commit SHA:
- Whether the decrypted libshacccg.suprx runtime module is installed:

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

- [x] Bench FVT1 loader: 749 vertices, 2,028 indices, 676 triangles.
- [x] Bench FTX1 texture: 512 × 256 RGBA8.
- [x] Bench appears at its original Oakvale position.
- [x] Three-object scene tested on physical hardware; user confirmed the bench is visible.

## Confirmed on build 01.14 — 2026-12-31

- [x] Both trader bridge material parts appear aligned at the original Oakvale location.
- [x] Cross focused the bridge; Triangle restored the map view.
- [x] User confirmed the complete bridge scene works on physical hardware.

## Confirmed on build 01.15 — 2026-12-31

- [x] VPK installs and launches with all 22 local FVT/FTX files.
- [x] Existing terrain, rock, bench and trader bridge remain visible.
- [x] Oakvale House 02's six parts loaded and were visible when focused with Start.
- [ ] Alpha-mask cutout edges visually confirmed separately.

## Build 01.16 — first playable movement prototype

- [ ] VPK installs and launches with the same 22 local FVT/FTX files.
- [ ] Temporary avatar appears at the Oakvale start point.
- [ ] Left stick moves the avatar in camera-relative directions.
- [ ] Right stick orbits the follow camera.
- [ ] Cross jumps; Square runs while held.
- [ ] Avatar stays grounded on uneven terrain and lands after jumping.
- [ ] Avatar cannot walk through the loaded rock, bench, bridge or house bounds.
- [ ] Triangle respawns at the start point.
- [ ] No major stutter, crash, missing scene asset or controller lock-up.

## Results

Add date, device, build commit and observed results here. Do not mark the gameplay stage complete based only on a host build or emulator.

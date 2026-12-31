# Physical PS Vita test checklist

Record the following for each test run:

- Vita model: OLED PCH-1000 / Slim PCH-2000 / PS TV
- Firmware and homebrew environment:
- VitaSDK version used to build:
- vitaGL package/version:
- VPK commit SHA:
- Whether the decrypted libshacccg.suprx runtime module is installed:

## Confirmed on build 01.09 — 2026-12-31

- [x] FVT1 terrain loader and 293 × 512 RGBA8 texture.
- [x] Textured Oakvale ground visible in 3D on physical hardware.

## Confirmed on build 01.10 — 2026-12-31

- [x] Controller-driven inspection camera works on the physical Vita.

## Confirmed on build 01.11 — 2026-12-31

- [x] Textured terrain and rock appear together on the physical Vita.

## Confirmed on build 01.12 — 2026-12-31

- [x] Bench appears at its original Oakvale position.

## Confirmed on build 01.14 — 2026-12-31

- [x] Trader bridge's two material parts appear aligned at the original Oakvale location.

## Confirmed on build 01.15 — 2026-12-31

- [x] Oakvale House 02's six parts loaded and were visible when focused with Start.

## Confirmed on build 01.16 — 2026-12-31

- [x] Temporary playable movement loop runs on the physical Vita.
- [x] User reported that the movement loop works.
- [x] Broad AABB blockers were identified as the invisible barriers.

## Build 01.17 — original young hero

- [ ] VPK installs with existing scene files plus StartOakValeYoungHero.fch.
- [ ] Original young hero appears with all four materials.
- [ ] Skin deformation and original idle/walk/jog/run/run-jump clips work.
- [ ] No major FPS drop or crash.

## Build 01.18 — original Oakvale opening navigation

- [ ] VPK installs with 22 scene .fvt/.ftx files, StartOakValeYoungHero.fch and the NVG1 navigation grid in ux0:data (24 files total).
- [ ] Player spawns at the original StartOakValeHSP marker near map coordinates X=83.8303, Y=209.8645.
- [ ] Player grounds against the FVT height sample at that position.
- [ ] Left stick movement follows the LEV Q_NewOakValeIntro_PreAttack ground-layer walkability raster.
- [ ] Blocked cells prevent movement; walkable and switchable cells are accepted.
- [ ] Player can leave the original start area along the paths and approach the populated part of the Oakvale map.
- [ ] Right stick camera, Cross jump, Square run and Triangle respawn still work.
- [ ] No major stutter, crash, missing hero or missing nav file.

## Results

Add date, device, build commit and observed results here. Do not mark the gameplay stage complete based only on a host build or emulator.

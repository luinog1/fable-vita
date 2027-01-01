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

## Build 01.17 / 01.18 — original hero and Oakvale navigation

- [ ] Original young hero appears with all four materials; skinning and idle/walk/jog/run/run-jump clips play correctly.
- [ ] Player spawns at StartOakValeHSP and is grounded on the FVT height sample.
- [ ] Left stick movement follows the LEV Q_NewOakValeIntro_PreAttack ground layer.
- [ ] Blocked navigation cells prevent movement; walkable and switchable cells are accepted.
- [ ] Camera, Cross jump, Square run and Triangle respawn work.

## Build 01.19 — static Oakvale HSP environment chunk

- [ ] VPK installs with existing scene files, FCH, NVG and StartOakVale_HSP_scene.oak in ux0:data (25 files total).
- [ ] Static buildings, fences, gates, props and set dressing appear at the original positions around the start marker.
- [ ] Multi-part objects preserve all material textures.
- [ ] The player can walk around the opening neighborhood without broad invisible AABB blockers.
- [ ] No major FPS drop, stutter, crash or missing texture.
- [ ] Existing terrain, rock, bench, trader bridge and House 02 continue to render.

## Results

Add date, device, build commit and observed results here. Do not mark the hardware stage complete based only on a host build or emulator.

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
- [x] Player responds to the left analog stick and the camera follows.
- [x] User reported that the movement loop works.
- [x] Identified broad AABB blockers as the reason the player could not approach scene objects; these are removed in 01.17.

## Build 01.17 — original young hero and Fable locomotion

- [ ] VPK installs with the same 22 .fvt / .ftx scene files plus StartOakValeYoungHero.fch in ux0:data.
- [ ] Original young hero model appears with its four original textures/material parts.
- [ ] Head, torso, arms, legs and facial/attachment bones deform correctly.
- [ ] Idle, walk, jog, run and run-jump transitions play and remain aligned with player movement.
- [ ] Left stick movement and third-person camera behave correctly.
- [ ] Cross jump lands on the terrain; Square selects the original run animation.
- [ ] No major FPS drop, stutter, crash, missing texture or model distortion.
- [ ] Character can move up to the house, bench, rock and bridge without invisible AABB barriers.
- [ ] Confirm model scale and ground contact on physical hardware.

## Results

Add date, device, build commit and observed results here. Do not mark the gameplay stage complete based only on a host build or emulator.

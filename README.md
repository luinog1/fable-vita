# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for **Fable: The Lost Chapters**.

This repository is a clean-room Vita-side prototype. It does **not** contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content.

> **Status: early 3D scene-rendering proof.** Build 01.15 adds glTF alpha-mask/blend render states and integrates Oakvale House 02 as a six-part, independently textured scene object. The terrain, rock, bench and trader bridge have been confirmed together on physical PS Vita hardware through build 01.14. House 02 and its alpha-cutout materials still require the build 01.15 hardware test.

## Current milestone

- [x] Create a standalone project and VitaSDK build.
- [x] Export and audit the user's first Fable map locally.
- [x] Convert the Oakvale ground mesh to FVT1 and its texture to FTX1.
- [x] Physically load and render the textured Oakvale ground in 3D.
- [x] Add and physically verify the controller-driven inspection camera.
- [x] Convert and physically render one Oakvale rock instance with its own texture.
- [x] Convert and physically render a wooden bench at its original scene position.
- [x] Replace per-object loading/drawing code with a data-driven static scene table.
- [x] Add a scene-object representation containing multiple independently textured parts.
- [x] Convert both primitives/materials of the Oakvale trader bridge locally with a shared world-space origin.
- [x] Physically verify build 01.14 renders the trader bridge's two material parts aligned together.
- [x] Add per-part OPAQUE, MASK and BLEND render states, including alpha test and depth-write handling.
- [x] Add Oakvale House 02 as a six-part scene object with two MASK materials.
- [ ] Physically verify the house and its transparent cutout textures in build 01.15.

## Scene assets

Build 01.15 expects 22 local files in `ux0:data`:

- `StartOakValeWest_terrain.fvt` / `.ftx` — terrain geometry and base-colour texture.
- `StartOakValeWest_rock.fvt` / `.ftx` — one static rock instance and texture.
- `StartOakValeWest_bench.fvt` / `.ftx` — one static bench instance and texture.
- `StartOakValeWest_bridge_p0.fvt` / `.ftx` — trader bridge primitive 0 and its material texture.
- `StartOakValeWest_bridge_p1.fvt` / `.ftx` — trader bridge primitive 1 and its material texture.
- `StartOakValeWest_house02_p0.fvt` / `.ftx` through `StartOakValeWest_house02_p5.fvt` / `.ftx` — six Oakvale House 02 primitives and their six material textures.

The scene manifest in `src/main.c` maps each object to one or more FVT/FTX pairs. Every primitive of a multi-part object is converted around the same world-space origin so the parts align when drawn with one object transform.

All files are converted from the user's own local GLB on the Intel Mac and transferred to the Vita using VitaShell FTP. No extracted or converted game asset is stored in this repository or uploaded as a GitHub Actions artifact.

## Textured scene viewer controls

- Left analog stick: pan the camera focus across the terrain.
- Right analog stick: orbit left/right and adjust camera pitch.
- L2 / R2: zoom in / out.
- D-pad up / down: raise / lower the camera's focus point.
- Square: focus the camera on the rock.
- Circle: focus the camera on the bench.
- Cross: focus the camera on the trader bridge.
- Start: focus the camera on Oakvale House 02.
- Triangle: reset the camera to the map overview.

The camera is an inspection/orbit camera, not a player character controller.

## Cloud build (GitHub Actions)

The workflow at [Build Vita VPK](.github/workflows/build-vita.yml) uses the official `vitasdk/vitasdk:2026.08` container. It installs VitaSDK `vitaGL`, compiles the app and packages the VPK.

1. Open the repository's **Actions** tab.
2. Select **Build Vita VPK** and open the latest successful run.
3. In **Artifacts**, download `fable-vita-vpk-...`.
4. Extract the ZIP; the `.vpk` is inside.

Each artifact is retained for 14 days. The cloud build compiles the app; testing still requires a physical PS Vita.

## Local build

```sh
export VITASDK="$HOME/vitasdk"
export PATH="$VITASDK/bin:$PATH"
vdpm install vitaGL
cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
cmake --build build --parallel
```

The VPK is generated in `build/fable_vita.vpk`.

## Game asset pipeline

The first Fable map remains on the user's Mac:

```text
~/FableData/exports/52879407306/StartOakValeWest.glb
```

The export contains 728 nodes, 156 mesh definitions, 135 embedded images and about 373,209 triangles across mesh instances. The terrain, rock, bench, trader bridge and House 02 are converted only by private local workflows running on the user's Intel Mac.

The trader bridge is `Things/node_207` / `MESH_VILLAGE_TOWN_TRADERBRIDGE_01`, with two primitives and two base-colour materials. Both primitives share the object origin at world position `[3543.5423642, 18.4043979, -884.7222434]`. House 02 is `Things/node_82` / `MESH_OAKVALE_HOUSE_02`, with six primitives (4,916 triangles total) and a shared origin at `[3478.77, 21.91, -853.975]`; two materials use glTF `MASK` alpha mode. Scene transforms are relative to the terrain center.

## Project boundaries

- `src/` contains the Vita application.
- `docs/` contains the porting plan, asset workflow and hardware test checklist.
- `tools/` contains host-side validation utilities; they must not modify the retail game installation.
- Game-derived files must remain outside Git. Do not commit `Fable.exe`, `.big` banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp). No retail game assets are copied into this repository.

## License

Project-authored code and build scripts are MIT-licensed. Third-party dependencies retain their own licenses; see `NOTICE.md`. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

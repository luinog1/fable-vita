# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for **Fable: The Lost Chapters**.

This repository is a clean-room Vita-side prototype. It does **not** contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content.

> **Status: early 3D scene-rendering proof.** Build 01.13 loads a data-driven list of independently textured FVT1 scene objects. The Oakvale terrain, rock and wooden bench have all been confirmed together on physical PS Vita hardware in build 01.12. This is not yet a playable Fable port.

## Current milestone

- [x] Create a standalone project and VitaSDK build.
- [x] Export and audit the user's first Fable map locally.
- [x] Convert the Oakvale ground mesh to FVT1 and its texture to FTX1.
- [x] Physically load and render the textured Oakvale ground in 3D.
- [x] Add and physically verify the controller-driven inspection camera.
- [x] Convert and physically render one Oakvale rock instance with its own texture.
- [x] Convert and physically render a wooden bench at its original scene position.
- [x] Replace per-object loading/drawing code with a data-driven static scene table.
- [ ] Physically verify build 01.13 still renders all three objects through the generic scene loop.
- [ ] Expand conversion and rendering to multi-primitive, multi-material assets.

## Scene assets

Build 01.13 currently expects six local files in `ux0:data`:

- `StartOakValeWest_terrain.fvt` / `.ftx` — terrain geometry and base-colour texture.
- `StartOakValeWest_rock.fvt` / `.ftx` — one static rock instance and texture.
- `StartOakValeWest_bench.fvt` / `.ftx` — one static bench instance and texture.

The manifest is the `g_scene[]` table in `src/main.c`. Each entry supplies a name, FVT path, FTX path, map-relative position and optional camera-focus button. Loading and drawing iterate over this table; adding another single-primitive object no longer requires another bespoke draw call.

All files are converted from the user's own local GLB on the Intel Mac and transferred to the Vita using VitaShell FTP. No extracted or converted game asset is stored in this repository or uploaded as a GitHub Actions artifact.

## Textured scene viewer controls

- Left analog stick: pan the camera focus across the terrain.
- Right analog stick: orbit left/right and adjust camera pitch.
- L2 / R2: zoom in / out.
- D-pad up / down: raise / lower the camera's focus point.
- Square: focus the camera on the rock.
- Circle: focus the camera on the bench.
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

It contains 728 nodes, 156 mesh definitions, 135 embedded images and about 373,209 triangles across mesh instances. The terrain, rock and bench are converted only by private local workflows running on the user's Intel Mac.

The bench is `Things/node_285` / `MESH_OBJECT_TOWNBENCH_01`, primitive 0. Its center is placed relative to the terrain's FVT1 center using the local conversion metadata. The GLB and output FVT/FTX files are not uploaded to GitHub.

## Project boundaries

- `src/` contains the Vita application.
- `docs/` contains the porting plan, asset workflow and hardware test checklist.
- `tools/` contains host-side validation utilities; they must not modify the retail game installation.
- Game-derived files must remain outside Git. Do not commit `Fable.exe`, `.big` banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp). No retail game assets are copied into this repository.

## License

Project-authored code and build scripts are MIT-licensed. Third-party dependencies retain their own licenses; see `NOTICE.md`. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

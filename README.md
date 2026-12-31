# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for **Fable: The Lost Chapters**.

This repository is a clean-room Vita-side prototype. It does **not** contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content.

> **Status: early 3D scene-rendering proof.** The app loads a locally converted Oakvale ground mesh and texture, plus one static rock instance at its original map position. Build 01.11 extends the scene to draw two independently textured FVT1 meshes and retains the controller-driven inspection camera. It is not yet a playable Fable port.

## Current milestone

- [x] Create a standalone project, separate from FableDecomp.
- [x] Add a VitaSDK build and VPK packaging.
- [x] Export and audit the user's first Fable map locally.
- [x] Convert the Oakvale ground mesh to FVT1 and its texture to FTX1.
- [x] Physically load and render the textured Oakvale ground in 3D.
- [x] Add and physically verify the controller-driven inspection camera.
- [x] Convert one small Oakvale rock instance to FVT1 + FTX1 locally.
- [ ] Physically verify the rock drawn at its original scene position.
- [ ] Add more scene objects and multi-material object support.

## Scene assets

The current scene expects four local files in `ux0:data`:

- `StartOakValeWest_terrain.fvt` — terrain geometry.
- `StartOakValeWest_terrain.ftx` — terrain base-colour texture.
- `StartOakValeWest_rock.fvt` — one static rock instance.
- `StartOakValeWest_rock.ftx` — the rock base-colour texture.

All four files are converted from the user's own local GLB on the Intel Mac and transferred to the Vita using VitaShell FTP. No extracted or converted game asset is stored in this repository or uploaded as a GitHub Actions artifact.

## Textured scene viewer controls

- Left analog stick: pan the camera focus across the terrain.
- Right analog stick: orbit left/right and adjust camera pitch.
- L2 / R2: zoom in / out.
- D-pad up / down: raise / lower the camera's focus point.
- Square: focus the camera on the new rock object.
- Triangle: reset the camera to the map overview.

The camera is an inspection/orbit camera, not a player character controller.

## Cloud build (GitHub Actions)

The workflow at [Build Vita VPK](.github/workflows/build-vita.yml) uses the official `vitasdk/vitasdk:2026.08` container. It installs VitaSDK `vitaGL`, compiles the app and packages the VPK.

1. Open the repository's **Actions** tab.
2. Select **Build Vita VPK** and open the latest successful run.
3. In **Artifacts**, download `fable-vita-vpk-...`.
4. Extract the ZIP; the `.vpk` is inside.

Each artifact is retained for 14 days. The cloud build compiles and packages the VPK; testing still requires a physical PS Vita.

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

It contains 728 nodes, 156 mesh definitions, 135 embedded images and about 373,209 triangles across mesh instances. The terrain and the selected rock object are converted only by private local workflows running on the user's Intel Mac.

The rock is `Things/node_288` / `MESH_LARGEROCK_LICHEN_05`, primitive 0. Its center is placed relative to the terrain's FVT1 center using the local conversion metadata. The GLB and output FVT/FTX files are not uploaded to GitHub.

## Project boundaries

- `src/` contains the Vita application.
- `docs/` contains the porting plan, asset workflow and hardware test checklist.
- `tools/` contains host-side validation utilities; it must not modify the retail game installation.
- Game-derived files must remain outside Git. Do not commit `Fable.exe`, `.big` banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp). No retail game assets are copied into this repository.

## License

Project-authored code and documentation are MIT-licensed. Third-party dependencies retain their own licenses; see `NOTICE.md`. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

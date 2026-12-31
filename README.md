# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for **Fable: The Lost Chapters**.

This repository is a clean-room Vita-side prototype. It does **not** contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content.

> **Status: early 3D renderer proof.** The app loads a locally converted Oakvale terrain mesh (FVT1) and its base-color texture (FTX1), then renders them through vitaGL. Build 01.10 adds a controller-driven terrain inspection camera. This is not yet a playable Fable port.

## Current milestone

- [x] Create a standalone project, separate from FableDecomp.
- [x] Add a VitaSDK CMake build and VPK packaging.
- [x] Build and physically test the initial diagnostic app on a PS Vita.
- [x] Export the user's first Fable map locally with FableForge: `StartOakValeWest.glb`.
- [x] Audit the local GLB structure: 728 nodes, 156 mesh definitions, 135 embedded images, no buffer-view range errors.
- [x] Convert the Oakvale terrain primitive to the local FVT1 mesh format.
- [x] Export the Oakvale terrain base-color texture to local FTX1 RGBA8.
- [x] Physically load and render the textured Oakvale terrain in 3D.
- [ ] Verify the new movable camera on a physical Vita.
- [ ] Add and render a static Oakvale object.
- [ ] Expand the renderer to additional scene meshes and materials.

## Textured terrain viewer controls

- Left analog stick: pan the camera focus across the terrain.
- Right analog stick: orbit left/right and adjust camera pitch.
- L2 / R2: zoom in / out.
- D-pad up / down: raise / lower the camera's focus point.
- Triangle: reset the camera to its initial view.

The camera is an inspection/orbit camera, not a player character controller. The real terrain mesh and texture are read from `ux0:data`; the game-derived files remain local to the user's own device and are not stored in this repository.

## Cloud build (GitHub Actions)

The workflow at [Build Vita VPK](.github/workflows/build-vita.yml) uses the official `vitasdk/vitasdk:2026.08` container. It installs the VitaSDK `vitaGL` package, compiles the app and packages the VPK.

1. Open the repository's **Actions** tab.
2. Select **Build Vita VPK** and open the latest successful run.
3. In **Artifacts**, download `fable-vita-vpk-...`.
4. Extract the ZIP; the `.vpk` is inside.

Each artifact is retained for 14 days. The cloud build compiles and packages the VPK; testing the renderer still requires a physical PS Vita.

## Local build

### macOS / Linux

```sh
export VITASDK="$HOME/vitasdk"   # adjust if VitaSDK is installed elsewhere
export PATH="$VITASDK/bin:$PATH"
vdpm install vitaGL

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
cmake --build build --parallel
```

The VPK is generated in `build/fable_vita.vpk`.

## Game asset pipeline

The first Fable map has been exported from the user's own installation and remains only on the user's Mac:

```text
~/FableData/exports/52879407306/StartOakValeWest.glb
```

The GLB is about 34.4 MB and contains 728 nodes, 156 mesh definitions, 301 primitives/materials, 135 embedded images and about 373,209 triangles across mesh instances. Its local inspection report is `StartOakValeWest.inspection.json` in the same folder.

The FVT1 terrain file and FTX1 texture are created by local-only workflows and transferred to the Vita over VitaShell FTP. No game-derived asset is included in this repository or uploaded as a GitHub Actions artifact.

## Project boundaries

- `src/` contains the Vita application.
- `docs/` contains the porting plan, asset workflow and hardware test checklist.
- `tools/` contains host-side validation utilities; it must not modify the retail game installation.
- Game-derived files must be generated from the user's own lawful copy and remain outside Git. Do not commit `Fable.exe`, `.big` banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp). No retail game assets are copied into this repository.

## License

Project-authored code and documentation are MIT-licensed. Third-party dependencies retain their own licenses; see [NOTICE.md](NOTICE.md). This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for **Fable: The Lost Chapters**.

This repository is a clean-room Vita-side prototype. It does **not** contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content.

> **Status: early 3D renderer proof.** The app now uses vitaGL to draw a small procedural terrain mesh with depth testing, vertex colors, VBOs and camera controls. It does not load the exported Oakvale GLB yet and is not a playable Fable port.

## Current milestone

- [x] Create a standalone project, separate from FableDecomp.
- [x] Add a VitaSDK CMake build and VPK packaging.
- [x] Build and physically test the initial diagnostic app on a PS Vita.
- [x] Export the user's first Fable map locally with FableForge: `StartOakValeWest.glb`.
- [x] Audit the local GLB structure: 728 nodes, 156 mesh definitions, 135 embedded images, no buffer-view range errors.
- [x] Add the first vitaGL 3D rendering path and a synthetic terrain test mesh.
- [ ] Build the new vitaGL VPK successfully.
- [ ] Test the 3D terrain renderer on a physical PS Vita.
- [ ] Convert and load a small part of the user's Oakvale export on the Vita.

## 3D renderer test

The current app generates a 40×40-cell terrain patch at runtime (1,681 vertices and 3,200 triangles). It is synthetic test geometry, not extracted Fable content. Its purpose is to validate the GPU path before introducing the real map.

Controls:

- D-pad left/right: rotate the terrain.
- D-pad up/down: change the camera pitch.
- START: exit.

The renderer uses [vitaGL](https://github.com/Rinnegatamante/vitaGL), an OpenGL wrapper that translates supported calls to the Vita's SceGxm GPU. **vitaGL requires the decrypted `libshacccg.suprx` runtime module on the console.** Follow the extraction guide linked in the vitaGL README before testing this build if that module is not already installed.

## Cloud build (GitHub Actions)

The workflow at [Build Vita VPK](.github/workflows/build-vita.yml) uses the official `vitasdk/vitasdk:2026.08` container. It installs the VitaSDK `vitaGL` package, compiles the app and packages the VPK.

1. Open the repository's **Actions** tab.
2. Select **Build Vita VPK** and open the latest successful run.
3. In **Artifacts**, download `fable-vita-vpk-...`.
4. Extract the ZIP; the `.vpk` is inside.

Each artifact is retained for 14 days. The cloud build compiles and packages the app; testing the renderer still requires a physical PS Vita.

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

The GLB has **not** been included in this repository or uploaded as a GitHub Actions artifact. The next asset step is a host-side converter that produces a compact, Vita-friendly static scene format with reduced draw calls, textures and memory use.

## Project boundaries

- `src/` contains the Vita application.
- `docs/` contains the porting plan, asset workflow and hardware test checklist.
- `tools/` contains host-side validation utilities; it must not modify the retail game installation.
- Game-derived files must be generated from the user's own lawful copy and remain outside Git. Do not commit `Fable.exe`, `.big` banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp). We will reuse public format knowledge and independently implement the Vita-facing runtime and converters. No retail game assets are copied into this repository.

## License

Project-authored code and documentation are MIT-licensed. Third-party dependencies retain their own licenses; see [NOTICE.md](NOTICE.md). This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for Fable: The Lost Chapters.

This repository is a clean-room Vita-side prototype. It does not contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content.

> Status: first playable movement prototype. Build 01.16 replaces the static inspection camera with a third-person player controller, terrain height sampling, jump/gravity, sprint, camera follow and simple collision against the currently loaded scene objects. The avatar is temporary low-poly geometry, not the original Fable hero. Physical Vita validation is pending.

## Current milestone

- [x] Create a standalone project and VitaSDK build.
- [x] Export and audit the user's first Fable map locally.
- [x] Convert the Oakvale ground mesh to FVT1 and its texture to FTX1.
- [x] Physically load and render the textured Oakvale ground in 3D.
- [x] Add and physically verify the controller-driven inspection camera.
- [x] Convert and physically render one Oakvale rock instance with its own texture.
- [x] Convert and physically render a wooden bench at its original scene position.
- [x] Convert and physically render both material parts of the Oakvale trader bridge.
- [x] Integrate six independently textured parts of Oakvale House 02, including two alpha-mask materials; user confirmed all parts loaded on hardware in build 01.15.
- [x] Add a third-person player controller with camera-relative movement.
- [x] Add terrain height sampling from the local FVT grid, plus jump and gravity.
- [x] Add sprint, camera follow/orbit/zoom and simple AABB scene-object collision.
- [ ] Physically test movement, terrain grounding, jump, sprint, collision and camera follow in build 01.16.
- [ ] Replace the temporary avatar with a converted Fable character and implement skeletal animation.
- [ ] Expand interactions, world streaming, NPCs and gameplay systems incrementally.

## Build 01.16 — first playable movement prototype

The playable test starts at the Oakvale terrain origin. Ground height is sampled from a compact grid constructed from the terrain FVT vertices. If the terrain file is not a regular grid, the runtime logs a warning and uses a flat fallback so the controller remains testable.

The first collision layer uses the loaded rock, bench, bridge and house mesh bounds as simple axis-aligned blockers. It is intentionally a prototype: it does not yet include slope/step limits, a capsule physics solver, doors, stairs, combat, interaction prompts or original Fable movement tuning.

### Controls

- Left analog stick: move relative to the camera direction.
- Right analog stick: orbit the third-person camera.
- Cross: jump.
- Square: sprint while held.
- L2 / R2: zoom the camera in / out.
- D-pad up / down: raise / lower the camera follow height.
- Triangle: respawn at the Oakvale start point.

The avatar is a temporary colored low-poly figure assembled from cubes. Its purpose is to validate the input, movement, jumping, grounding, collision and camera loop before character extraction and animation work.

## Scene assets

Build 01.16 still expects the same 22 local files in ux0:data:

- StartOakValeWest_terrain.fvt / .ftx — terrain geometry and base-colour texture.
- StartOakValeWest_rock.fvt / .ftx — one static rock instance and texture.
- StartOakValeWest_bench.fvt / .ftx — one static bench instance and texture.
- StartOakValeWest_bridge_p0.fvt / .ftx and StartOakValeWest_bridge_p1.fvt / .ftx — trader bridge primitives and material textures.
- StartOakValeWest_house02_p0.fvt / .ftx through StartOakValeWest_house02_p5.fvt / .ftx — six Oakvale House 02 primitives and their material textures.

Every primitive of a multi-part object is converted around the same world-space origin so the parts align when drawn with one object transform.

All files are converted from the user's own local GLB on the Intel Mac and transferred to the Vita using VitaShell FTP. No extracted or converted game asset is stored in this repository or uploaded as a GitHub Actions artifact.

## Build and test

The Build Vita VPK workflow uses the official vitasdk/vitasdk:2026.08 container, installs vitaGL, compiles the app and packages the VPK.

1. Open the repository's Actions tab.
2. Select Build Vita VPK and open the latest successful run.
3. In Artifacts, download the fable-vita-vpk archive.
4. Extract the ZIP and install the VPK on the PS Vita.

Each artifact is retained for 14 days. The cloud build compiles the app; testing the movement and rendering still requires a physical PS Vita.

## Local build

    export VITASDK="$HOME/vitasdk"
    export PATH="$VITASDK/bin:$PATH"
    vdpm install vitaGL
    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
    cmake --build build --parallel

The VPK is generated in build/fable_vita.vpk.

## Game asset pipeline

The first Fable map remains on the user's Mac at:

    ~/FableData/exports/52879407306/StartOakValeWest.glb

The export contains 728 nodes, 156 mesh definitions, 135 embedded images and about 373,209 triangles across mesh instances. The terrain, rock, bench, trader bridge and House 02 are converted only by private local workflows running on the user's Intel Mac.

The trader bridge is Things/node_207 / MESH_VILLAGE_TOWN_TRADERBRIDGE_01. House 02 is Things/node_82 / MESH_OAKVALE_HOUSE_02, with six primitives (4,916 triangles total) and two glTF MASK materials. Scene transforms are relative to the terrain center.

## Project boundaries

- src/ contains the Vita application.
- docs/ contains the porting plan, asset workflow and hardware test checklist.
- tools/ contains host-side validation utilities; they must not modify the retail game installation.
- Game-derived files must remain outside Git. Do not commit Fable.exe, .big banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: https://github.com/BuffJesus/FableDecomp. No retail game assets are copied into this repository.

## License

Project-authored code and build scripts are MIT-licensed. Third-party dependencies retain their own licenses; see NOTICE.md. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

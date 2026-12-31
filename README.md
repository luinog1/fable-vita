# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for Fable: The Lost Chapters.

This repository contains only project-authored runtime code and build scripts. Original game banks, extracted geometry, textures, animation data and converted character packages remain on the owner's Mac and PS Vita.

> Build 01.17 — first original-character playable slice. The player is now the original young hero (MESH_YOUNGHERO_02), with the original 76-bone hierarchy, four skinned materials and locomotion clips from Fable's HeroUnclothed animation rig. The cube placeholder and the broad invisible AABB blockers have been removed. This is the beginning of a playable Oakvale slice, not yet a complete port of Fable's engine, campaign or world.

## Build 01.17

- Original young hero mesh: 4 primitives, 5,466 triangles, 4,104 skinned vertices and 76 bones.
- Original Fable texture sets embedded in the local FCH1 character package.
- Original clips: ANIM_HERO_IDLE, ANIM_HERO_WALK, ANIM_HERO_JOG, ANIM_HERO_RUN and ANIM_HERO_RUN_JUMP_01.
- CPU skinning with interpolated local bone transforms and inverse-bind matrices, uploaded to dynamic Vita vertex buffers.
- Third-person follow camera and camera-relative movement.
- Terrain height sampling from the locally converted Oakvale ground grid.
- Removed the previous broad per-object AABB collision barriers. Character movement is currently limited to the terrain footprint; the original .lev navigation/collision data and doors/obstacles are the next engine integration task.
- The current Oakvale environment still contains the converted terrain, rock, bench, trader bridge and House 02. It is not yet the complete 727-instance scene export.

### Controls

- Left analog stick: move relative to the camera.
- Right analog stick: orbit the third-person camera.
- Cross: jump (uses the original hero jump clip).
- Square: run.
- L / R: zoom the camera.
- D-pad up / down: adjust camera follow height.
- Triangle: respawn at the Oakvale start point.

## Local game data required

Build 01.17 expects the existing 22 .fvt / .ftx scene files in ux0:data, plus:

- StartOakValeYoungHero.fch — original young hero, four textures/material parts, skeleton and the five original animation clips.

The FCH1 package is generated on the owner's Intel Mac from the local graphics.big and textures.big banks, then transferred to the Vita using VitaShell FTP. It is not stored in GitHub or Actions artifacts.

The local conversion output is:

    ~/FableData/exports/52879407306/StartOakValeYoungHero.fch

The source installation and FCH1 package are never modified by the Vita application.

## Build and install

The Build Vita VPK GitHub Actions workflow uses the official vitasdk/vitasdk:2026.08 container, installs vitaGL, compiles the application and packages the VPK.

1. Open the repository's Actions tab.
2. Open the latest successful Build Vita VPK run.
3. Download the VPK artifact and extract it.
4. Install the VPK on the PS Vita.

The cloud build compiles runtime code only; the Fable character and scene assets stay local.

### Local build

    export VITASDK="$HOME/vitasdk"
    export PATH="$VITASDK/bin:$PATH"
    vdpm install vitaGL
    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
    cmake --build build --parallel

The VPK is generated in build/fable_vita.vpk.

## Project stages

The current goal is an original-content playable slice of the Oakvale opening, not an executable wrapper.

1. Original young hero, original locomotion and third-person camera.
2. Full Oakvale static scene, original .lev navigation and collision.
3. Interaction, doors, NPCs and scripted opening sequences.
4. Combat, equipment, inventory, quests, dialogue, audio and save/load.
5. Region streaming, memory/frame profiling and additional Albion areas.

A stage is accepted only after it builds and is tested on physical Vita hardware. Full-game compatibility and performance remain unproven.

## Project boundaries

- src/ contains the Vita application and local FCH/FVT/FTX loaders.
- docs/ contains the porting plan and physical hardware checklist.
- tools/ contains host-side validation/conversion utilities in the private local-tools repository.
- Do not commit Fable.exe, .big banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The public BuffJesus/FableDecomp project is used as a format and reverse-engineering reference. It is not a ready-made Vita engine or a dependency of this repository.

## License

Project-authored code and build scripts are MIT-licensed. Third-party dependencies retain their own licenses; see NOTICE.md. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

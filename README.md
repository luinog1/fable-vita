# Fable Vita

[![Build Vita VPK](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml/badge.svg)](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

A native PlayStation Vita homebrew port research project for Fable: The Lost Chapters.

This repository contains only project-authored runtime code and build scripts. Original game banks, extracted geometry, textures, animation data and converted character/navigation packages remain on the owner's Mac and PS Vita.

> Build 01.18 — original young hero + first Oakvale opening navigation slice. The player uses the original young hero model, a 76-bone rig, five Fable locomotion clips, the original StartOakValeHSP spawn marker, the terrain height field and the walkability raster decoded from the matching StartOakValeWest.lev pre-attack navigation tree. Physical validation of the hero and navigation is still pending.

## Build 01.18

- Original young hero mesh: MESH_YOUNGHERO_02, 4 primitives, 5,466 triangles and 76 bones.
- Original hero texture/material sets and Fable clips: idle, walk, jog, run and run-jump.
- CPU skeletal skinning with interpolated local bone transforms and inverse-bind matrices, uploaded to dynamic Vita vertex buffers.
- Third-person camera and camera-relative movement.
- Original start marker: HOLY_SITE_PLAYER_START with script name StartOakValeHSP.
- Terrain grounding from the locally converted Oakvale ground grid.
- Navigation data decoded from the exact StartOakValeWest.lev paired with the current GLB export, using its Q_NewOakValeIntro_PreAttack section, ground layer, 0.5-unit cells (256×448 raster).
- Movement only enters navigation cells marked navigable or switchable. Switchable cells are currently allowed; door/key state transitions are not yet implemented.
- Previous broad scene-object AABB blockers remain removed. This avoids the invisible walls from the earlier movement proof and replaces them with the original level walkability raster.
- The visible environment still contains the converted terrain, rock, bench, trader bridge and House 02. It is not yet the complete 727-instance Oakvale scene.

### Controls

- Left analog stick: move relative to the camera, limited by original ground navigation.
- Right analog stick: orbit the third-person camera.
- Cross: jump (original hero jump clip).
- Square: run.
- L / R: zoom the camera.
- D-pad up / down: adjust camera follow height.
- Triangle: respawn at the original Oakvale start marker.

## Local game data required

Build 01.18 expects the 22 existing .fvt / .ftx scene files in ux0:data, plus:

- StartOakValeYoungHero.fch — original young hero model, textures, skeleton and five animations.
- StartOakValeWest_Q_NewOakValeIntro_PreAttack_layer0_halfunit.nvg — 256×448 navigation raster from the matching original LEV. The file is 114,708 bytes.

Total: 24 local runtime files in ux0:data.

The FCH1 package and NVG1 raster are generated on the owner's Intel Mac from the local graphics.big, textures.big and FinalAlbion.wad banks. They are transferred to the Vita using VitaShell FTP and are not stored in GitHub or Actions artifacts.

The coordinate transform verified against the original terrain is:

- local X = TNG X - 64
- local Z = 112 - TNG Y
- player ground height comes from the FVT terrain grid; the TNG start marker is used for X/Z.

## Build and install

The Build Vita VPK GitHub Actions workflow uses the official vitasdk/vitasdk:2026.08 container, installs vitaGL, compiles the application and packages the VPK.

1. Open the repository's Actions tab.
2. Open the latest successful Build Vita VPK run.
3. Download the VPK artifact and extract it.
4. Install the VPK on the PS Vita.

The cloud build compiles runtime code only; Fable character, scene and navigation data stay local.

### Local build

    export VITASDK="$HOME/vitasdk"
    export PATH="$VITASDK/bin:$PATH"
    vdpm install vitaGL
    cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
    cmake --build build --parallel

The VPK is generated in build/fable_vita.vpk.

## Project stages

The current objective is the original Oakvale opening slice, not an executable wrapper.

1. Original young hero, Fable locomotion clips, third-person camera and original start point.
2. Expand the full Oakvale scene and integrate more detailed LEV collision, nav layers and state changes.
3. Add opening cutscenes, interactions, doors, NPCs and scripted story triggers.
4. Port combat, equipment, inventory, quests, dialogue, audio and save/load.
5. Add region streaming, memory/frame profiling and expand to other Albion areas.

A stage is accepted only after it builds and is tested on physical Vita hardware. Full-game compatibility and performance remain unproven.

## Project boundaries

- src/ contains the Vita application and local FCH/FVT/FTX/NVG loaders.
- docs/ contains the porting plan and physical hardware checklist.
- tools/ contains host-side validation/conversion utilities in the private local-tools repository.
- Do not commit Fable.exe, .big/.wad banks, .lev/.tng files, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The public BuffJesus/FableDecomp project is used as a format and reverse-engineering reference. It is not a ready-made Vita engine or a dependency of this repository.

## License

Project-authored code and build scripts are MIT-licensed. Third-party dependencies retain their own licenses; see NOTICE.md. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

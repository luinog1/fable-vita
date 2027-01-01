# Fable Vita

[Build workflow](https://github.com/luinog1/fable-vita/actions/workflows/build-vita.yml)

Native PlayStation Vita port research project for Fable: The Lost Chapters. The repository contains project-authored runtime code only. Original game banks, extracted geometry, textures, animation data and converted character/navigation packages remain on the owner's Mac and PS Vita.

> Build 01.19 — original young hero and Oakvale opening environment chunk. The player uses MESH_YOUNGHERO_02, a 76-bone rig, five Fable locomotion clips, the original StartOakValeHSP spawn marker, the terrain height field and the walkability raster decoded from the matching StartOakValeWest.lev pre-attack navigation tree. A new OAK2 bundle loads a static neighborhood around the original start marker. Physical validation of the expanded scene is pending.

## Build 01.19

- Original young hero mesh: 4 primitives, 5,466 triangles and 76 bones.
- Original hero texture/material sets and Fable clips: idle, walk, jog, run and run-jump.
- CPU skeletal skinning with interpolated local bone transforms and inverse-bind matrices, uploaded to dynamic Vita vertex buffers.
- Third-person camera and camera-relative movement.
- Original start marker: HOLY_SITE_PLAYER_START with script name StartOakValeHSP.
- Terrain grounding from the locally converted Oakvale ground grid.
- Navigation data decoded from the exact StartOakValeWest.lev, using Q_NewOakValeIntro_PreAttack ground layer at 0.5-unit cells (256×448).
- Movement only enters cells marked navigable or switchable. Switchable cells are currently allowed; door/key state transitions are not yet implemented.
- New OAK2 bundle loads static objects within a 25-unit radius of StartOakValeHSP, keeping each object's original transform, multiple primitives, original base-colour texture and OPAQUE/MASK alpha mode. Textures are de-duplicated and shared between parts.
- Skinned/animated characters are excluded from this static chunk; NPCs need their own animation/entity runtime.
- Broad scene-object AABB blockers remain removed. The original ground navigation raster is the first movement constraint; vertical walls/doors and dynamic collision are still being ported.
- The original Oakvale map is not yet fully populated: this build loads the opening neighborhood, not all scene instances.

### Controls

- Left analog stick: move relative to the camera, limited by original ground navigation.
- Right analog stick: orbit the third-person camera.
- Cross: jump (original hero jump clip).
- Square: run.
- L / R: zoom the camera.
- D-pad up / down: adjust camera follow height.
- Triangle: respawn at the original Oakvale start marker.

## Local game data required

Build 01.19 expects the 22 existing FVT1/FTX1 scene files in ux0:data, plus:
- StartOakValeYoungHero.fch — original young hero model, textures, skeleton and five animations.
- StartOakValeWest_Q_NewOakValeIntro_PreAttack_layer0_halfunit.nvg — original 256×448 LEV ground-navigation raster.
- StartOakVale_HSP_scene.oak — OAK2 static neighborhood bundle around the original player start, with shared RGBA texture payloads.

Total: 25 local runtime files in ux0:data.

The FCH1, NVG1 and OAK2 packages are generated on the owner's Intel Mac from local graphics.big, textures.big, FinalAlbion.wad and StartOakValeWest.glb data. They are transferred to the Vita using VitaShell FTP and are never stored in GitHub or Actions artifacts.

The coordinate transform verified against the original terrain is:
- local X = TNG X - 64
- local Z = 112 - TNG Y
- player ground height comes from the FVT terrain grid; the TNG start marker is used for X/Z.

## Build and install

The Build Vita VPK workflow uses the official vitasdk/vitasdk:2026.08 container, installs vitaGL, compiles the application and packages the VPK. Download the latest successful artifact from the repository Actions tab, extract the ZIP, and install the VPK on the PS Vita.

The cloud build compiles runtime code only; Fable character, scene and navigation data stay local.

## Project stages

The current objective is the original Oakvale opening slice, not an executable wrapper.

1. Original young hero, Fable locomotion clips, third-person camera, original start point and first static neighborhood.
2. Expand the full Oakvale scene and integrate additional LEV collision, nav layers, doors and state changes.
3. Add opening cutscenes, interactions, doors, NPCs and scripted story triggers.
4. Port combat, equipment, inventory, quests, dialogue, audio and save/load.
5. Add region streaming, memory/frame profiling and expand to other Albion areas.

A stage is accepted only after it builds and is tested on physical Vita hardware. Full-game compatibility and performance remain unproven.

## Project boundaries

- src/ contains the Vita application and local FCH/FVT/FTX/NVG/OAK loaders.
- docs/ contains the porting plan and physical hardware checklist.
- tools/ contains host-side validation/conversion utilities in the private local-tools repository.
- Do not commit Fable.exe, .big/.wad banks, .lev/.tng files, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The public BuffJesus/FableDecomp project is used as a format and reverse-engineering reference. It is not a ready-made Vita engine or a dependency of this repository.

## License

Project-authored code and build scripts are MIT-licensed. Third-party dependencies retain their own licenses; see NOTICE.md. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material.

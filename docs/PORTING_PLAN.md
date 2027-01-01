# Fable Vita porting plan

## Goal

Build a native ARM homebrew application for PlayStation Vita that can run Fable: The Lost Chapters game logic and present game content using Vita-native graphics, input, audio, storage and timing services. This is a long-term reverse-engineering and engine-port project, not an executable wrapper or a promise of full-game performance.

## Stage 1 — technical audit

- [x] Audit the public FableDecomp reverse-engineering project and its format documentation.
- [x] Identify the Vita-facing systems that need native implementations: renderer, world streaming, animation, collision/physics, entity lifecycle, AI, scripting/quests, audio and save/load.

## Stage 2 — Vita runtime and rendering foundation

- [x] Create a standalone VitaSDK project and VPK build.
- [x] Confirm the app shell and controller input loop on physical hardware.
- [x] Verify vitaGL VBO/EBO rendering, depth and perspective.
- [x] Load the converted Oakvale terrain and texture.
- [x] Load and display the rock, bench and trader bridge at their Oakvale scene positions.
- [x] Load all six House 02 parts and alpha-mask materials; user confirmed the model loaded on hardware.
- [ ] Verify alpha-cutout edges and profile scene performance separately.

## Stage 3 — original hero and playable opening

- [x] Identify original young hero MESH_YOUNGHERO_02 in the local graphics.big.
- [x] Confirm 76 bones, four skinned primitives and 5,466 triangles.
- [x] Match HeroUnclothed clips to the hero skeleton by bone names and parent hierarchy.
- [x] Export local FCH1 package with original textures, skin weights, skeleton, inverse binds and five animation clips.
- [x] Add FCH1 runtime loading, pose sampling, skeletal skinning and dynamic VBO drawing.
- [x] Use original idle, walk, jog, run and run-jump clips.
- [x] Resolve original StartOakValeHSP spawn from the matching TNG.
- [x] Resolve the correct map-axis transform by comparing TNG marker heights to the FVT terrain grid.
- [x] Decode the exact StartOakValeWest.lev Q_NewOakValeIntro_PreAttack ground navigation layer to NVG1.
- [x] Integrate the NVG1 walkability gate into player movement.
- [x] Export a local OAK2 static neighborhood bundle around the original HSP start, with shared textures.
- [x] Add OAK2 runtime loading and include the chunk in the scene draw loop.
- [ ] Physically test original model appearance, correct materials, skin deformation, clip transitions, spawn position, navigation and new static environment on PS Vita.
- [ ] Tune character scale, camera follow, movement speed and jump using hardware observations.

## Stage 4 — original Oakvale world and world-state navigation

- [ ] Convert and render the remaining Oakvale buildings, vegetation, props, doors and required scene instances from the local GLB.
- [ ] Add region-based chunk loading/unloading for the rest of the map.
- [ ] Load the second vertical navigation layer and post-attack navigation state.
- [ ] Implement switchable cell state transitions and connect them to door/quest events.
- [ ] Add navigation-aware collision for vertical surfaces, buildings, fences and other obstacles beyond the ground walkability raster.
- [ ] Add NPC/actor skinning and animation, AI, and collision-aware navigation across the full village.
- [ ] Profile memory, CPU and GPU cost on real Vita hardware.

## Stage 5 — opening sequence and gameplay systems

- [ ] Rebuild the opening Oakvale sequence using its original camera/animation/story clips and trigger data.
- [ ] Port interaction prompts, doors, pickups and basic NPC behavior.
- [ ] Port combat, equipment, inventory, quests, dialogue and reputation systems incrementally.
- [ ] Add sound effects, music playback, save/load and persistent player state.

## Stage 6 — world streaming and campaign expansion

- [ ] Implement resource streaming and unload/reload of world regions.
- [ ] Profile CPU/GPU/memory on physical Vita before setting draw distance, LOD, texture sizes and NPC budgets.
- [ ] Expand from the Oakvale opening to other Albion regions only after the first slice is stable.

## Acceptance rule

A stage is complete only when its output is reproducible and tested on the intended target. A host-side compile or screenshot is not evidence that the Vita hardware path works. Full-game compatibility and a target frame rate remain open questions until measured on hardware.

# Fable Vita porting plan

## Goal

Build a native ARM homebrew application for PlayStation Vita that can run Fable: The Lost Chapters game logic and present game content using Vita-native graphics, input, audio, storage and timing services. This is a long-term reverse-engineering and engine-port project, not an executable wrapper or a promise of full-game performance.

## Stage 1 — technical audit (completed)

- Audited the public `BuffJesus/FableDecomp` repository and its modern C++23 layer.
- Identified reusable format knowledge for `.big` banks, LZO1X, GBANK textures, saves and compiled meshes.
- Identified missing Vita-facing systems: the game renderer, world streaming, animation runtime, collision/physics, entity lifecycle, AI and quest/gameplay integration.
- Selected the PC TLC build as the primary research baseline.

## Stage 2 — Vita runtime and first image (completed as a diagnostic milestone)

- [x] Create a clean, independent repository.
- [x] Add a VitaSDK build and VPK packaging.
- [x] Confirm the app shell and controller/input loop on hardware.

## Stage 3 — asset conversion (first map export completed)

- [x] Build the FableForge CLI locally on the user's Intel Mac without uploading game files.
- [x] Export `StartOakValeWest` from the user's own Fable TLC installation.
- [x] Audit the local GLB: 728 nodes, 156 mesh definitions, 135 embedded images.
- [x] Convert the Oakvale ground primitive to local FVT1.
- [x] Export the terrain base-colour texture to local FTX1 RGBA8.
- [x] Convert one static Oakvale rock instance to local FVT1 (186 vertices, 228 triangles).
- [x] Export the rock's base-colour texture to local FTX1 RGBA8.
- [ ] Expand conversion to multi-primitive objects and additional scene materials.
- [x] Keep all extracted and converted game content outside Git and Actions artifacts.

## Stage 4 — 3D rendering proof (in progress)

- [x] Select vitaGL as the initial accelerated OpenGL route.
- [x] Verify basic client-array, depth, VBO and EBO drawing on a physical Vita.
- [x] Verify a continuously rotating perspective cube on hardware.
- [x] Verify a procedural terrain grid on hardware.
- [x] Load the Oakvale ground mesh from an external FVT1 file.
- [x] Load the Oakvale ground texture from an external FTX1 file.
- [x] Verify the controllable camera on a physical Vita.
- [ ] Load and draw the additional Oakvale rock mesh and texture on a physical Vita.
- [ ] Add a loader for the small static scene format from Stage 3.
- [ ] Render a second static prop or building from Oakvale.

## Stage 5 — gameplay systems

- Recover and port subsystems incrementally: transforms, entity/component lifecycle, animation, collision, physics, input mapping, AI, scripting/quests, audio and save/load.
- Use PC retail behavior and the FableDecomp reconstruction as references; write Vita-specific platform adapters.
- Gate each subsystem on small, reproducible tests.

## Stage 6 — world streaming and optimization

- Implement region loading/unloading, resource budgets and asynchronous I/O.
- Profile CPU/GPU/memory on real Vita hardware before choosing draw distance, LOD, texture sizes and NPC budgets.
- Only then expand the playable area and campaign coverage.

## Acceptance rule

A stage is complete only when its output is reproducible and tested on the intended target. A host-side compile or screenshot is not evidence that the Vita hardware path works. Full-game compatibility and a target frame rate remain open questions until measured on hardware.

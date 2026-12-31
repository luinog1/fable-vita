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
- [x] Add a VitaSDK CMake build and VPK packaging.
- [x] Build and install the initial diagnostic viewer on a physical Vita.
- [x] Confirm the app shell and controller/input loop.

## Stage 3 — asset conversion (first map export completed)

- [x] Build the FableForge CLI locally on the user's Intel Mac without uploading game files.
- [x] Export `StartOakValeWest` from the user's own Fable TLC installation.
- [x] Audit the GLB container and embedded resources locally.
- [x] Convert the Oakvale terrain primitive to the local FVT1 mesh format.
- [x] Export its base-color texture to the local FTX1 RGBA8 format.
- [ ] Expand the converter to support additional scene meshes, materials and texture sets.
- [ ] Add broader scene-level bounds, texture-dimension, material and geometry validation.
- [x] Keep all extracted and converted game content outside Git.

## Stage 4 — 3D rendering proof (in progress)

- [x] Select vitaGL as the initial accelerated OpenGL route.
- [x] Build vitaGL in GitHub Actions with its startup splashscreen disabled and debug symbols retained.
- [x] Verify basic client-array drawing on a physical Vita.
- [x] Verify depth-buffer ordering on a physical Vita.
- [x] Verify VBO-backed vertex/color drawing on a physical Vita.
- [x] Verify EBO/index-buffer drawing on a physical Vita.
- [x] Verify a continuously rotating perspective cube using VBO + EBO and depth testing on a physical Vita.
- [x] Verify a procedural terrain grid with depth testing and vertex colors on a physical Vita.
- [x] Load and draw the Oakvale ground mesh from an external FVT1 file on a physical Vita.
- [x] Load and draw the Oakvale terrain's original albedo texture from an external FTX1 file on a physical Vita.
- [ ] Verify controllable camera pan, orbit, pitch and zoom on a physical Vita.
- [ ] Add a loader for the small static scene format from Stage 3.
- [ ] Render one static object from Oakvale.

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

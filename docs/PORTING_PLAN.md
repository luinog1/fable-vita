# Fable Vita porting plan

## Goal

Build a native ARM homebrew application for PlayStation Vita that can run Fable: The Lost Chapters game logic and present game content using Vita-native graphics, input, audio, storage and timing services. This is a long-term reverse-engineering and engine-port project, not an executable wrapper or a promise of full-game performance.

## Stage 1 — technical audit (completed)

- Audited the public BuffJesus/FableDecomp repository and its modern C++23 layer.
- Identified reusable format knowledge for .big banks, LZO1X, GBANK textures, saves and compiled meshes.
- Identified missing Vita-facing systems: the game renderer, world streaming, animation runtime, collision/physics, entity lifecycle, AI and quest/gameplay integration.
- Selected the PC TLC build as the primary research baseline.

## Stage 2 — Vita runtime and first image (completed)

- [x] Create a clean, independent project and VitaSDK VPK build.
- [x] Confirm the app shell and controller/input loop on hardware.

## Stage 3 — asset conversion (in progress)

- [x] Build FableForge locally on the user's Intel Mac.
- [x] Export and audit StartOakValeWest from the user's own installation.
- [x] Convert the Oakvale ground primitive to local FVT1 and its texture to FTX1.
- [x] Convert one static Oakvale rock instance to local FVT1 + FTX1.
- [x] Convert one static Oakvale bench instance to local FVT1 + FTX1.
- [x] Convert both trader-bridge primitives and their separate base-colour materials.
- [x] Convert all six Oakvale House 02 primitives and their base-colour textures locally.
- [x] Add per-part OPAQUE, MASK and BLEND rendering states.
- [x] Keep all extracted and converted game content outside Git and Actions artifacts.

## Stage 4 — 3D rendering proof (completed for the current Oakvale slice)

- [x] Select vitaGL as the initial accelerated OpenGL route.
- [x] Verify client-array, depth, VBO and EBO drawing on a physical Vita.
- [x] Verify a continuously rotating perspective cube and procedural terrain on hardware.
- [x] Load the Oakvale ground mesh and original albedo texture from external FVT1/FTX1 files.
- [x] Verify the inspection camera on physical hardware.
- [x] Load and draw the rock mesh and texture at its original Oakvale position.
- [x] Load and draw the bench mesh and texture at its original Oakvale position.
- [x] Implement data-driven scene objects with multiple independently textured parts.
- [x] Physically verify the trader bridge's two primitives render aligned together.
- [x] Load the six parts of Oakvale House 02 in build 01.15; user confirmed the house loaded on hardware.
- [ ] Separately verify alpha-cutout edges and profile multi-part scene performance.

## Stage 5 — first playable loop (in progress)

- [x] Replace free camera pan with a player-controlled third-person movement loop.
- [x] Move relative to the camera and follow the player with an orbit camera.
- [x] Sample ground elevation from the regular Oakvale terrain vertex grid.
- [x] Add a first jump/gravity implementation and run modifier.
- [x] Use loaded scene-object bounds for an initial static collision layer.
- [ ] Physically verify movement, terrain grounding, jump, collision and camera behavior on PS Vita.
- [ ] Tune speed, jump arc, collision radius, terrain sampling and camera distances from hardware observations.
- [ ] Replace the temporary debug avatar with the original player character mesh and animation.

## Stage 6 — gameplay systems and world expansion

- Recover and port subsystems incrementally: transforms, entity/component lifecycle, animation, collision/physics, input mapping, AI, scripting/quests, audio and save/load.
- Use PC retail behavior and the FableDecomp reconstruction as references; write Vita-specific platform adapters.
- Implement interactions, combat and stateful world entities only after the movement loop is stable.

## Stage 7 — world streaming and optimization

- Implement region loading/unloading, resource budgets and asynchronous I/O.
- Profile CPU/GPU/memory on real Vita hardware before choosing draw distance, LOD, texture sizes and NPC budgets.
- Expand the playable area only after measurements.

## Acceptance rule

A stage is complete only when its output is reproducible and tested on the intended target. A host-side compile or screenshot is not evidence that the Vita hardware path works. Full-game compatibility and a target frame rate remain open questions until measured on hardware.

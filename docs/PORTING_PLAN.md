# Fable Vita porting plan

## Goal

Build a native ARM homebrew application for PlayStation Vita that can run Fable: The Lost Chapters game logic and present game content using Vita-native graphics, input, audio, storage and timing services. This is a long-term reverse-engineering and engine-port project, not an executable wrapper or a promise of full-game performance.

## Stage 1 — technical audit (completed)

- Audited the public `BuffJesus/FableDecomp` repository and its modern C++23 layer.
- Identified reusable format knowledge for `.big` banks, LZO1X, GBANK textures, saves and compiled meshes.
- Identified missing Vita-facing systems: the game renderer, world streaming, animation runtime, collision/physics, entity lifecycle, AI and quest/gameplay integration.
- Selected the PC TLC build as the primary research baseline.

## Stage 2 — Vita runtime and first image (in progress)

- [x] Create a clean, independent repository.
- [x] Add a VitaSDK CMake build and VPK packaging.
- [x] Add a `libvita2d` image viewer and input loop.
- [x] Load `ux0:data/fablevita/title.png` or show a diagnostic fallback screen.
- [ ] Compile the VPK using the actual VitaSDK toolchain.
- [ ] Install and smoke-test on a physical Vita.
- [ ] Extract/convert one small title asset from the user's own PC installation, without committing it.

## Stage 3 — asset conversion

- Read only the minimum required `.big` bank entries from a user-supplied Fable TLC installation.
- Convert the title/front-end image to a Vita-friendly PNG or compact runtime texture format.
- Record source entry IDs, dimensions, format, conversion settings and hashes in local logs; do not commit proprietary output.
- Add repeatable host-side tests for decoder output and bounds handling.

## Stage 4 — 3D rendering proof

- Port/implement mesh and material readers for the specific Fable formats needed by one static scene.
- Add a small SceGxm renderer (or a measured `vitaGL` route if it materially reduces implementation cost) with depth testing, vertex/index buffers, texture binding, camera transforms and basic lighting.
- Target one static mesh and one small region before animated characters.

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

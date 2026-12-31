# First map asset pipeline milestone

## Current source export

The first map export completed locally from the user's own Fable: The Lost Chapters installation:

```text
~/FableData/exports/52879407306/StartOakValeWest.glb
```

A local structural inspection found:

- GLB 2.0, about 34.4 MB.
- 728 nodes and 156 mesh definitions.
- 301 triangle primitives and 301 materials.
- 135 embedded images/textures.
- About 373,209 triangles across referenced mesh instances.
- No buffer-view range errors or invalid accessor-to-bufferView references in the audit.

The mesh includes the terrain scene and a `Things` hierarchy for placed objects. The export log reported 725 placed things out of 874 candidates and no foliage instances for this map. The model and inspection JSON remain local on the Mac; neither was uploaded to GitHub.

## Vita runtime direction

The current Vita app has an early vitaGL renderer proof using a synthetic terrain grid. It does not load glTF or the Oakvale export yet.

The next converter should not copy the full desktop GLB directly to the Vita. It should produce a compact static-scene package with:

- Positions and indices in Vita-friendly binary buffers.
- Normals and UVs only where the runtime needs them.
- Material grouping/batching to reduce the 301 source primitives/material bindings.
- Reduced texture sizes and a memory budget suitable for the Vita.
- A small manifest containing section bounds and offsets for streaming.

Start with the terrain alone. After that works on hardware, add one static object and one texture, then evaluate the full Things hierarchy.

## Source material and safety

Use only a copy of Fable: The Lost Chapters that the user is entitled to use. The project does not provide `Fable.exe`, `.big` archives, decoded textures, or other game files.

Keep extracted, decoded, resized and converted game content outside Git. This is an engineering workflow, not permission to redistribute game assets.

## Local workflow

1. Run the private `fable-vita-local-tools` workflow on the Mac self-hosted runner to export a map.
2. Use the private local inspection workflow to validate the GLB structure.
3. Inspect and convert the terrain section first.
4. Copy only the locally generated test package to `ux0:data/fablevita/` for a physical Vita test.
5. Record source entry IDs, dimensions, format, conversion settings and hashes in local logs; do not commit proprietary output.

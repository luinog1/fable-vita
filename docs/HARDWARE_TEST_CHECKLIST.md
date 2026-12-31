# Physical PS Vita test checklist

Record the following for each test run:

- Vita model: OLED PCH-1000 / Slim PCH-2000 / PS TV
- Firmware and homebrew environment:
- VitaSDK version used to build:
- vitaGL package/version:
- VPK commit SHA:
- Whether the decrypted `libshacccg.suprx` runtime module is installed:

## Confirmed on build 01.09 — 2026-12-31

- [x] FVT1 terrain loader: 29,025 vertices, 172,032 indices, 57,344 triangles.
- [x] FTX1 texture loader: 293 × 512 RGBA8 uploaded successfully.
- [x] Textured Oakvale terrain visible in 3D on physical hardware.

## Camera test — build 01.10

- [ ] VPK installs from VitaShell without an error.
- [ ] App launches and the textured Oakvale terrain remains visible.
- [ ] Left stick pans the camera focus across the terrain.
- [ ] Right stick rotates the view and adjusts its pitch.
- [ ] L2 zooms in and R2 zooms out.
- [ ] D-pad up/down adjusts the focus height.
- [ ] Triangle restores the default camera.
- [ ] No major stutter, stuck input or loss of the texture while moving the camera.

## Results

Add date, device and observed results here. Do not mark the hardware stage complete based only on Vita3K or a host build.

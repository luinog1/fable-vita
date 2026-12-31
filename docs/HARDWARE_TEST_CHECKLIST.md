# Physical PS Vita test checklist

Record the following for each test run:

- Vita model: OLED PCH-1000 / Slim PCH-2000 / PS TV
- Firmware and homebrew environment:
- VitaSDK version used to build:
- vitaGL package/version:
- VPK commit SHA:
- Whether the decrypted `libshacccg.suprx` runtime module is installed:

## 3D terrain prototype

- [ ] VPK installs from VitaShell without an error.
- [ ] Fable Vita appears in LiveArea and launches.
- [ ] vitaGL initializes without a shader/runtime error.
- [ ] A colored terrain surface is visible with perspective and depth.
- [ ] D-pad left/right rotates the terrain.
- [ ] D-pad up/down adjusts camera pitch.
- [ ] START exits the application cleanly.
- [ ] Repeated launches do not leave the display in a broken state.

## Results

Add date, device and observed results here. Do not mark the hardware stage complete based only on Vita3K or a host build.

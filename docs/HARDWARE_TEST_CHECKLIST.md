# Physical PS Vita test checklist

Record the following for each test run:

- Vita model: OLED PCH-1000 / Slim PCH-2000 / PS TV
- Firmware and homebrew environment:
- VitaSDK version used to build:
- `libvita2d` package/version:
- VPK commit SHA:
- Whether `ux0:data/fablevita/title.png` was present:

## Smoke tests

- [ ] VPK installs from VitaShell without an error.
- [ ] Fable Vita appears in LiveArea and launches.
- [ ] With no PNG present, the fallback screen is visible.
- [ ] `START` exits the application cleanly.
- [ ] A valid 960×544 PNG loads and is centered without cropping.
- [ ] A wide PNG is scaled to fit while preserving aspect ratio.
- [ ] A missing or corrupt PNG falls back without crashing.
- [ ] Repeated launches do not leak memory or leave the display in a broken state.

## Results

Add date, device and observed results here. Do not mark the hardware stage complete based only on Vita3K or a host build.

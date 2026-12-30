# Fable Vita

A native PlayStation Vita homebrew port research project for **Fable: The Lost Chapters**.

This repository is a clean-room Vita-side prototype. It does **not** contain the original game executable, game assets, extracted textures, sounds, models, or other proprietary content. The first milestone is deliberately small: build a Vita VPK that can load and display a PNG supplied by the user from their own game installation.

> **Status: Stage 2 / first runtime scaffold.** The app shell and PNG-loading path are implemented. It has not yet been compiled with VitaSDK or tested on a physical Vita in this workspace.

## Current milestone

- [x] Create a standalone project, separate from `FableDecomp`.
- [x] Add a VitaSDK CMake build and VPK packaging.
- [x] Add a `libvita2d`-based viewer for `ux0:data/fablevita/title.png`.
- [x] Add a fallback screen for when the title image is absent.
- [ ] Build the VPK with VitaSDK + `libvita2d`.
- [ ] Install and test on a physical PS Vita.
- [ ] Produce the first title texture from a user-owned Fable TLC installation.

## Requirements

- A PS Vita running homebrew (HENkaku / Ensō) and VitaShell.
- [VitaSDK](https://vitasdk.org/) installed on the development computer.
- CMake and Ninja or Make.
- `libvita2d` and its VitaSDK dependencies. With the current `vdpm` package manager, install it with `vdpm install libvita2d`. The maintained package listing is at [libvita2d package](https://vitasdk.org/vitasdk-web/package/libvita2d.html); upstream source is [xerpi/libvita2d](https://github.com/xerpi/libvita2d).

The code uses the VitaSDK toolchain and `libvita2d` for 2D GPU texture presentation. `libvita2d` is an external dependency and is not vendored here.

## Build

### macOS / Linux

```sh
export VITASDK="$HOME/vitasdk"   # adjust if VitaSDK is installed elsewhere
export PATH="$VITASDK/bin:$PATH"

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$VITASDK/share/vita.toolchain.cmake"
cmake --build build --parallel
```

The VPK is generated in `build/fable_vita.vpk`.

### Windows (PowerShell)

```powershell
$env:VITASDK = "C:\vitasdk"      # adjust to your installation
$env:Path = "$env:VITASDK\bin;$env:Path"

cmake -S . -B build -DCMAKE_TOOLCHAIN_FILE="$env:VITASDK/share/vita.toolchain.cmake" -G Ninja
cmake --build build --parallel
```

Or run `./build.ps1` after setting `VITASDK`.

## Install and test

1. Copy `build/fable_vita.vpk` to the Vita (VitaShell USB or FTP) and install it with VitaShell.
2. Create `ux0:data/fablevita/` on the memory card.
3. Copy a PNG image you are entitled to use to `ux0:data/fablevita/title.png`.
4. Launch **Fable Vita**. The image should be scaled to fit the 960×544 display. Press **START** to exit.

Without `title.png`, the app displays a built-in diagnostic/fallback screen. This lets us verify the VPK and input/render loop before the game-specific asset pipeline is ready.

To inspect a candidate PNG on the computer:

```sh
python tools/check_title_png.py /path/to/title.png
```

## Project boundaries

- `src/` contains the Vita application.
- `docs/` contains the porting plan, asset workflow and hardware test checklist.
- `tools/` contains host-side validation utilities; it must not modify the retail game installation.
- Game-derived files must be generated from the user's own lawful copy and remain outside Git. Do not commit `Fable.exe`, `.big` banks, extracted assets, converted content, retail PDBs, or screenshots containing proprietary game material.

## Relationship to FableDecomp

The PC reverse-engineering project is a research reference, not a dependency of this repository: [BuffJesus/FableDecomp](https://github.com/BuffJesus/FableDecomp). We will reuse public format knowledge and independently implement the Vita-facing runtime and converters. No code or assets are copied from that project in this initial scaffold.

## License

Project-authored code and documentation are MIT-licensed. This does not grant rights to Fable: The Lost Chapters, its assets, trademarks, or other third-party material. See [LICENSE](LICENSE) and [NOTICE.md](NOTICE.md).

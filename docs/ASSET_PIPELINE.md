# First asset pipeline milestone

## Current contract

The Vita viewer expects exactly one image at:

```text
ux0:data/fablevita/title.png
```

The image is read by `vita2d_load_PNG_file`; it is not embedded in the VPK and does not have to be committed to this repository. A wide image is scaled uniformly to fit within 848×390 pixels on the 960×544 screen.

## Source material

Use only a copy of Fable: The Lost Chapters that you are entitled to use. The project does not provide `Fable.exe`, `.big` archives, decoded textures, or other game files.

The public [FableDecomp research repository](https://github.com/BuffJesus/FableDecomp) documents the retail `.big` container and GBANK texture formats and provides host-side tools. Its current texture module documents decoding of many frontend and world texture entries. The exact export command and image chosen for the Vita build still need a small, reproducible extraction test; no game-derived output is checked in here.

## Safe workflow

1. On the host PC, work from a user-owned Fable TLC installation or a private copy of its data files.
2. Extract one known frontend/title texture with a read-only workflow.
3. Convert it to PNG without overwriting the original bank.
4. Run `python tools/check_title_png.py <file.png>`.
5. Copy the PNG to `ux0:data/fablevita/title.png` with VitaShell USB or FTP.
6. Launch Fable Vita and confirm fit, orientation, colors and memory behavior on real hardware.

Keep extracted, decoded, resized and converted game content outside Git. This is an engineering workflow, not permission to redistribute game assets.

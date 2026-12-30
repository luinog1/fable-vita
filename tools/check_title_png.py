#!/usr/bin/env python3
"""Read-only PNG header validation for the first Fable Vita image milestone."""

from __future__ import annotations

import argparse
import struct
import sys
from pathlib import Path

PNG_SIGNATURE = b"\x89PNG\r\n\x1a\n"


def inspect_png(path: Path) -> tuple[int, int, int, int, int]:
    with path.open("rb") as stream:
        signature = stream.read(8)
        if signature != PNG_SIGNATURE:
            raise ValueError("File does not have a PNG signature.")

        chunk_header = stream.read(8)
        if len(chunk_header) != 8:
            raise ValueError("Truncated PNG: missing IHDR chunk header.")
        length, chunk_type = struct.unpack(">I4s", chunk_header)
        if chunk_type != b"IHDR" or length != 13:
            raise ValueError("PNG does not begin with a valid 13-byte IHDR chunk.")

        ihdr = stream.read(13)
        if len(ihdr) != 13:
            raise ValueError("Truncated PNG: incomplete IHDR chunk.")
        width, height, bit_depth, color_type, compression, filtering, interlace = struct.unpack(
            ">IIBBBBB", ihdr
        )

    if width == 0 or height == 0:
        raise ValueError("PNG dimensions must be non-zero.")
    if width > 4096 or height > 4096:
        raise ValueError(f"PNG is unusually large ({width}x{height}); maximum recommended is 4096x4096.")
    if compression != 0 or filtering != 0 or interlace not in (0, 1):
        raise ValueError("Unsupported PNG header settings.")

    return width, height, bit_depth, color_type, interlace


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("png", type=Path, help="PNG to inspect (never modified)")
    args = parser.parse_args()

    if not args.png.is_file():
        print(f"ERROR: file not found: {args.png}", file=sys.stderr)
        return 2

    try:
        width, height, bit_depth, color_type, interlace = inspect_png(args.png)
    except (OSError, ValueError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 2

    color_names = {0: "grayscale", 2: "RGB", 3: "indexed", 4: "grayscale+alpha", 6: "RGBA"}
    print(f"PNG: {args.png}")
    print(f"Dimensions: {width} x {height}")
    print(f"Bit depth: {bit_depth}")
    print(f"Color type: {color_names.get(color_type, f'unknown ({color_type})')}")
    print(f"Interlaced: {'yes' if interlace else 'no'}")
    print("Header check: PASS (full decode is performed by libvita2d/libpng on the Vita)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())

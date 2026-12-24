"""Draws packaging/icon.svg as the Windows program's icon, an .ico holding the sizes Windows shows."""

import argparse
import io
import pathlib

import resvg_py
from PIL import Image

ICON = pathlib.Path(__file__).resolve().parent.parent / "packaging/icon.svg"
SIZES = (16, 20, 24, 32, 40, 48, 64, 128, 256)


def draw(size: int) -> Image.Image:
    return Image.open(io.BytesIO(bytes(resvg_py.svg_to_bytes(svg_path=str(ICON), width=size, height=size)))).convert("RGBA")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out", type=pathlib.Path, help="the .ico to write")
    out = parser.parse_args().out
    out.parent.mkdir(parents=True, exist_ok=True)
    *smaller, largest = map(draw, SIZES)
    largest.save(out, format="ICO", sizes=[(size, size) for size in SIZES], append_images=smaller)


if __name__ == "__main__":
    main()

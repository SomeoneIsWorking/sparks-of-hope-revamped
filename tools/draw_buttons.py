"""Draws the shared Xbox button pictures as coverage masks for the program: <out>.h and <out>.cpp.

Each glyph is 128x128, the size of a cell of the game's sheet, one byte for each pixel.
"""

import argparse
import io
import pathlib
import sys

import resvg_py
from PIL import Image

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "external/port-assets"))

import port_assets  # noqa: E402

SET = "gamepad-flat"
SIZE = 128


def mask(path: pathlib.Path) -> bytes:
    png = bytes(resvg_py.svg_to_bytes(svg_path=str(path), width=SIZE, height=SIZE))
    picture = Image.open(io.BytesIO(png)).convert("RGBA")
    if picture.size != (SIZE, SIZE):
        raise SystemExit(f"{path} was drawn as {picture.size}")
    return picture.getchannel("A").tobytes()


def constant(name: str) -> str:
    return "k" + "".join(part.capitalize() for part in name.split("_"))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", type=pathlib.Path, help="path of the two files without their endings")
    out = parser.parse_args().out
    names = port_assets.names(SET)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.with_suffix(".h").write_text(
        "#pragma once\n\n#include <array>\n#include <cstddef>\n#include <cstdint>\n\n"
        "/// Made by tools/draw_buttons.py.\nnamespace sparks::button_glyphs {\n\n"
        f"inline constexpr std::size_t kSize = {SIZE};\nusing Mask = std::array<std::uint8_t, kSize * kSize>;\n"
        + "".join(f"extern const Mask {constant(name)};\n" for name in names)
        + "\n} // namespace sparks::button_glyphs\n")
    with out.with_suffix(".cpp").open("w") as source:
        source.write(f'#include "{out.name}.h"\n\nnamespace sparks::button_glyphs {{\n')
        for name in names:
            pixels = ",".join(map(str, mask(port_assets.path(SET, name))))
            source.write(f"\nconst Mask {constant(name)}{{{pixels}}};\n")
        source.write("\n} // namespace sparks::button_glyphs\n")


if __name__ == "__main__":
    main()

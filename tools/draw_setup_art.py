"""Draws the pictures of the window that asks for game files, as PNG files inside a header and a source file."""

import argparse
import pathlib

import resvg_py

PACKAGING = pathlib.Path(__file__).resolve().parent.parent / "packaging"
PICTURES = {"kPicture": ("setup-picture.svg", 1920, 1080), "kEmblem": ("setup-emblem.svg", 512, 512)}


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out", type=pathlib.Path, help="path of the two files without their endings")
    out = parser.parse_args().out
    out.parent.mkdir(parents=True, exist_ok=True)
    out.with_suffix(".h").write_text(
        "#pragma once\n\n#include <cstdint>\n#include <span>\n\n/// PNG files, made by tools/draw_setup_art.py.\nnamespace sparks::setup_art {\n\n"
        + "".join(f"extern const std::span<const std::uint8_t> {name};\n" for name in PICTURES)
        + "\n} // namespace sparks::setup_art\n")
    with out.with_suffix(".cpp").open("w") as source:
        source.write(f'#include "{out.name}.h"\n\n#include <array>\n\nnamespace sparks::setup_art {{\n')
        for name, (file, width, height) in PICTURES.items():
            png = bytes(resvg_py.svg_to_bytes(svg_path=str(PACKAGING / file), width=width, height=height))
            source.write(f"\nstatic const std::array<std::uint8_t, {len(png)}> {name}File{{{','.join(map(str, png))}}};\n"
                         f"const std::span<const std::uint8_t> {name}{{{name}File}};\n")
        source.write("\n} // namespace sparks::setup_art\n")


if __name__ == "__main__":
    main()

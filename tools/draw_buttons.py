"""Draws the shared pictures of controllers, their buttons and the keyboard's keys for the program: <out>.h and <out>.cpp.

Each is a square of RGBA pixels, as large as its cell on the games' sheets.
"""

import argparse
import io
import pathlib
import sys

import resvg_py
from PIL import Image, ImageDraw, ImageFilter

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "external/port-assets"), str(ROOT / "external/port-assets/tools")]

import draw_keyboard  # noqa: E402
import port_assets  # noqa: E402

BUTTONS = "gamepad-xbox360"
PLAYSTATION = "gamepad-playstation"
BUTTON_SIZE = 128
LETTERS = "gamepad-flat"
KENNEY = "kenney-"
# Kenney leaves an eighth of the box empty at each edge; the games' own pictures reach further out.
KENNEY_ZOOM = 64 / 53
KENNEY_GROUND = "#1c1c22"
# Twice the rim, as a part of the picture, and how much finer it is drawn first.
KENNEY_RIM = 0.055
KENNEY_DETAIL = 2
CROSS = ("dpad", "dpad_left", "dpad_right", "dpad_up", "dpad_down", "dpad_horizontal", "dpad_vertical")
DEVICES = "devices"
DEVICE_SIZE = 100
# The set, its picture, the size and the name in the program.
PICTURES = [
    *((BUTTONS, name, BUTTON_SIZE, name) for name in (
        "face_a", "face_b", "face_x", "face_y", "lb", "rb", "lt", "rt", "view", "menu", *CROSS)),
    # Its cross is the other set's.
    *((PLAYSTATION, name, BUTTON_SIZE, f"playstation_{name}") for name in (
        "face_a", "face_b", "face_x", "face_y", "lb", "rb", "lt", "rt", "view", "menu")),
    *((LETTERS, name, BUTTON_SIZE, f"cut_{name}") for name in ("face_a", "face_b")),
    *((DEVICES, name, DEVICE_SIZE, name) for name in ("gamepad_flat", "keyboard")),
]
CONTROLLERS = "controllers"
KEYBOARD = "keyboard"
ARROWS = ("arrow_left", "arrow_right", "arrow_up", "arrow_down")
KEYS = ("ENTER", "ESC", "SHIFT", "CTRL", "TAB", *"ACDEFIJKLMQRSVW")
# A wider cap would be a thin line of small letters in a square.
WIDEST_KEY = 120
# A key alone, as one of two and as one of four.
KEY_SIZES = {128: "", 64: "_half", 42: "_third"}


def draw(path: pathlib.Path, size: int) -> bytes:
    png = bytes(resvg_py.svg_to_bytes(svg_path=str(path), width=size, height=size))
    picture = Image.open(io.BytesIO(png)).convert("RGBA")
    if picture.size != (size, size):
        raise SystemExit(f"{path} was drawn as {picture.size}")
    return picture.tobytes()


def draw_kenney(path: pathlib.Path, size: int) -> bytes:
    """On a dark ground with a thin rim: the marks are holes, and the games lay a red B on red and white keys on white."""
    whole = round(size * KENNEY_ZOOM / 2) * 2 * KENNEY_DETAIL
    edge = (whole - size * KENNEY_DETAIL) // 2
    drawn = Image.open(io.BytesIO(bytes(resvg_py.svg_to_bytes(svg_path=str(path), width=whole, height=whole)))).convert("RGBA")
    alpha = drawn.getchannel("A")
    outside = alpha.point(lambda value: 255 if value > 127 else 0)
    ImageDraw.floodfill(outside, (0, 0), 128)
    rim = round(size * KENNEY_DETAIL * KENNEY_RIM / 2) * 2 + 1
    ground = Image.new("RGBA", drawn.size, KENNEY_GROUND)
    ground.putalpha(outside.point(lambda value: 0 if value == 128 else 255).filter(ImageFilter.MaxFilter(rim)))
    ground.alpha_composite(drawn)
    end = edge + size * KENNEY_DETAIL
    return ground.crop((edge, edge, end, end)).resize((size, size), Image.Resampling.BOX).tobytes()


def kenney() -> list[tuple[str, int, bytes]]:
    """Kenney's pictures of what the others show, and of every key in each size."""
    buttons = [(f"kenney_{make}_{name}", BUTTON_SIZE, draw_kenney(port_assets.path(KENNEY + make, name), BUTTON_SIZE))
               for make in ("xbox", "playstation")
               for name in ("face_a", "face_b", "face_x", "face_y", "lb", "rb", "lt", "rt", "view", "menu", *CROSS)]
    names = (*ARROWS, *(f"key_{key.lower()}" for key in KEYS))
    return buttons + [(f"kenney_{name}{ending}", size, draw_kenney(port_assets.path(KENNEY + KEYBOARD, name), size))
                      for name in names for size, ending in KEY_SIZES.items()]


def rasterize(size: int, **source: str) -> bytes:
    # The longer side fills the square, the other is centred.
    png = bytes(resvg_py.svg_to_bytes(**source, width=size, font_files=[str(port_assets.key_font())], skip_system_fonts=True))
    drawn = Image.open(io.BytesIO(png)).convert("RGBA")
    picture = Image.new("RGBA", (size, size))
    picture.paste(drawn, (0, (size - drawn.height) // 2))
    return picture.tobytes()


def keys() -> list[tuple[str, int, bytes]]:
    """The name in the program, the size and the pixels of every key."""
    sources = {name: {"svg_path": str(port_assets.path(KEYBOARD, name))} for name in ARROWS}
    sources |= {f"key_{key.lower()}": {"svg_string": draw_keyboard.cap(min(draw_keyboard.label_width(key), WIDEST_KEY), key)} for key in KEYS}
    return [(name + ending, size, rasterize(size, **source))
            for name, source in sources.items() for size, ending in KEY_SIZES.items()]


def controllers() -> list[tuple[str, int, bytes]]:
    return [(f"{name}_controller", DEVICE_SIZE, rasterize(DEVICE_SIZE, svg_path=str(port_assets.path(CONTROLLERS, name))))
            for name in ("xbox", "playstation")]


def constant(name: str) -> str:
    return "k" + "".join(part.capitalize() for part in name.split("_"))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", type=pathlib.Path, help="path of the two files without their endings")
    out = parser.parse_args().out
    pictures = [(made, size, draw(port_assets.path(assets, name), size)) for assets, name, size, made in PICTURES]
    pictures += controllers() + keys() + kenney()
    out.parent.mkdir(parents=True, exist_ok=True)
    out.with_suffix(".h").write_text(
        "#pragma once\n\n#include <array>\n#include <cstdint>\n\n"
        "/// Made by tools/draw_buttons.py.\nnamespace sparks::button_glyphs {\n\n"
        "/// Pixels with red in the lowest byte and alpha in the highest.\n"
        + "".join(f"extern const std::array<std::uint32_t, {size * size}> {constant(made)};\n" for made, size, _ in pictures)
        + "\n} // namespace sparks::button_glyphs\n")
    with out.with_suffix(".cpp").open("w") as source:
        source.write(f'#include "{out.name}.h"\n\nnamespace sparks::button_glyphs {{\n')
        for made, size, picture in pictures:
            pixels = ",".join(map(str, memoryview(picture).cast("I")))
            source.write(f"\nconst std::array<std::uint32_t, {size * size}> {constant(made)}{{{pixels}}};\n")
        source.write("\n} // namespace sparks::button_glyphs\n")


if __name__ == "__main__":
    main()

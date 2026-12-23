"""Writes the game files the port is known to work with, from recomplauncher.json, as a C++ header.

Fails when README.md lacks the CRC32 of one of them.
"""

import argparse
import json
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("out", type=pathlib.Path, help="the header to write")
    out = parser.parse_args().out
    inputs = json.loads((ROOT / "recomplauncher.json").read_text())["inputs"]
    dumps = [dump for item in inputs for dump in item.get("dumps", [])]
    readme = (ROOT / "README.md").read_text().lower()
    for dump in dumps:
        if dump["crc32"] not in readme:
            raise SystemExit(f"README.md does not list {dump['name']}, CRC32 {dump['crc32']}")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(
        "#pragma once\n\n#include <array>\n#include <string_view>\n\n"
        "/// Made by tools/list_accepted_files.py.\nnamespace sparks {\n\n"
        "struct AcceptedFile {\n  std::string_view name;\n  std::string_view crc32;\n};\n"
        f"inline constexpr std::array<AcceptedFile, {len(dumps)}> kAcceptedFiles{{{{\n"
        + "".join(f'    {{.name = "{dump["name"]}", .crc32 = "{dump["crc32"]}"}},\n' for dump in dumps)
        + "}};\n\n} // namespace sparks\n")


if __name__ == "__main__":
    main()

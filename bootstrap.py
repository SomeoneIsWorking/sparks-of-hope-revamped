"""Builds the game's program from this checkout and starts it in a window.

A window asks for the game's files the first time, unless .env names their folders (SPARKS_GAME_FOLDER, SPARKS_KEY_FOLDER).
README.md says where saves and logs go.
"""

import argparse
import os
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent / "tools"))

import player_build  # noqa: E402
import settings  # noqa: E402


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--built", action="store_true", help="start the build already there; build only when there is none")
    parser.add_argument("--title", choices=("sparks-of-hope", "kingdom-battle"), help="play this game without asking which")
    arguments = parser.parse_args()
    program = player_build.PROGRAM
    if not (arguments.built and program.exists()):
        program = player_build.build()
    chosen = [f"--title={arguments.title}"] if arguments.title else []
    os.execve(program, [str(program), *chosen], settings.read_settings())


if __name__ == "__main__":
    main()

"""Builds the game's program from this checkout and starts it in a window.

The game's packages and keys come from the folders named in .env (SPARKS_GAME_FOLDER, SPARKS_KEY_FOLDER). Saves go to
~/.config/sparks-of-hope-revamped/saves. The run's log is ~/.local/state/sparks-of-hope-revamped/game.log, the one before it
previous.log.
"""

import argparse
import os
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent / "tools"))

import player_build  # noqa: E402
import settings  # noqa: E402

NAME = "sparks-of-hope-revamped"


def open_log() -> int:
    """Keeps the last run's log beside the new one."""
    state = pathlib.Path(os.environ.get("XDG_STATE_HOME") or pathlib.Path.home() / ".local/state") / NAME
    state.mkdir(parents=True, exist_ok=True)
    log = state / "game.log"
    if log.exists():
        log.replace(state / "previous.log")
    return os.open(log, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--built", action="store_true", help="start the build already there; build only when there is none")
    arguments = parser.parse_args()
    program = player_build.PROGRAM
    if not (arguments.built and program.exists()):
        program = player_build.build()
    log = open_log()
    os.dup2(log, sys.stdout.fileno())
    os.dup2(log, sys.stderr.fileno())
    os.execve(program, [str(program)], settings.read_settings())


if __name__ == "__main__":
    main()

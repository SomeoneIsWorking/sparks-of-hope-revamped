"""Installs the player's build on another of the player's machines, with a menu entry, and adds it to openSU there.

Copies build/player's program and its libraries over ssh to ~/Games/sparks-of-hope on that machine. It plays the packages and
keys already there; nothing of the game is copied. Refuses while the installed copy runs. Saves are not touched.
"""

import argparse
import pathlib
import shlex
import subprocess
import sys
import tempfile

import player_build

NAME = "sparks-of-hope-revamped"
TITLE = "Sparks of Hope: Revamped"
FOLDER = "Games/sparks-of-hope"
ICON = pathlib.Path.home() / f".local/share/icons/{NAME}.png"
LIBRARIES = ("switchport_packages.so", "switchport_shaders.so")

START = """#!/bin/sh
# Starts Sparks of Hope: Revamped; the log of the run is kept beside the one before it.
here=$(dirname "$(readlink -f "$0")")
state=${{XDG_STATE_HOME:-$HOME/.local/state}}/{name}
mkdir -p "$state"
[ ! -f "$state/game.log" ] || mv "$state/game.log" "$state/previous.log"
export LD_LIBRARY_PATH="$here/lib${{LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}}"
export SPARKS_GAME_FOLDER={games} SPARKS_KEY_FOLDER={keys} SPARKS_FULLSCREEN="${{SPARKS_FULLSCREEN-1}}"
exec "$here/sparks-of-hope" > "$state/game.log" 2>&1
"""

ENTRY = """[Desktop Entry]
Type=Application
Name={title}
Comment=The PC port of Mario + Rabbids Sparks of Hope
Exec={folder}/play.sh
TryExec={folder}/play.sh
Path={folder}
Icon={folder}/icon.png
Categories=Game;
Terminal=false
"""


def remote(host: str, command: str) -> str:
    return subprocess.run(["ssh", host, command], check=True, stdout=subprocess.PIPE, text=True).stdout.strip()


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("host", help="the ssh name of the player's account there")
    parser.add_argument("--games", required=True, help="the folder of the game's packages on that machine")
    parser.add_argument("--keys", required=True, help="the folder of prod.keys on that machine")
    arguments = parser.parse_args()
    if not player_build.PROGRAM.exists():
        raise SystemExit("no player's build: run tools/player_build.py first")
    home = remote(arguments.host, "pwd -P")
    folder = f"{home}/{FOLDER}"
    remote(arguments.host, f"test -d {shlex.quote(arguments.games)} && test -f {shlex.quote(arguments.keys)}/prod.keys")
    if remote(arguments.host, f"readlink /proc/[0-9]*/exe 2>/dev/null | grep -Fx {shlex.quote(folder)}/sparks-of-hope || true"):
        raise SystemExit("the game is running there: install after it ends")
    with tempfile.TemporaryDirectory() as made:
        start, entry = pathlib.Path(made, "play.sh"), pathlib.Path(made, f"{NAME}.desktop")
        start.write_text(START.format(name=NAME, games=shlex.quote(arguments.games), keys=shlex.quote(arguments.keys)))
        entry.write_text(ENTRY.format(title=TITLE, folder=folder))
        start.chmod(0o755)
        entry.chmod(0o755)
        libraries = [player_build.SWITCHPORT / "build/managed/lib" / name for name in LIBRARIES]
        remote(arguments.host, f"mkdir -p {shlex.quote(folder)}/lib")
        for sources, target in (([player_build.PROGRAM, start], f"{folder}/"), (libraries, f"{folder}/lib/"),
                                ([ICON], f"{folder}/icon.png"), ([entry], f"{home}/.local/share/applications/"),
                                ([entry], f"{home}/Desktop/")):
            subprocess.run(["rsync", "-a", *sources, f"{arguments.host}:{target}"], check=True)
    # openSU keeps a shortcut under the program it starts, so adding the shortcut again would list the game twice.
    listed = [line.split("\t") for line in remote(arguments.host, "~/.local/bin/opensu games list").splitlines()]
    if not any(game[-1] == f"{folder}/play.sh" for game in listed):
        remote(arguments.host, f"~/.local/bin/opensu games add ~/.local/share/applications/{NAME}.desktop --title {shlex.quote(TITLE)}")
    print(f"installed in {folder} and in openSU")
    return 0


if __name__ == "__main__":
    sys.exit(main())

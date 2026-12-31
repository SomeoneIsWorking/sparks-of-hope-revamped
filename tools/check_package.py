"""Plays a release package from a player's own start until the game is drawn, and keeps a picture of it to look at.

An AppImage runs hidden, a ZIP under Wine. Sparks of Hope goes into the first saved file of --saves, Kingdom Battle as far as it
gets by itself. Exits 0 when the game got there; the picture and the AppImage's log are in scratch/package-check/, the ZIP's log is in
scratch/wine/. A release is published only after this for both packages, and after a look at the pictures.
"""

import argparse
import pathlib
import sys
import time

import package_run
import settings

FOLDER = settings.ROOT / "scratch/package-check"


def play(run: package_run.PackageRun, title: str, until: float) -> None:
    """Waits for the game to be in play, or for Kingdom Battle to run."""
    while (state := package_run.state()) != "playing":
        if run.ended():
            raise SystemExit(f"the game ended; its log: {run.log}")
        if time.monotonic() > until:
            raise SystemExit(f"the game did not get into play: {state}; its log: {run.log}")
        if state is not None and title != "sparks-of-hope":
            return
        if state == "main menu":
            package_run.ask("/start-file?0")
        elif state is not None:
            package_run.ask("/skip-opening")
        time.sleep(1)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("package", type=pathlib.Path, help="the AppImage or Windows ZIP")
    parser.add_argument("--title", choices=package_run.TITLES, default="sparks-of-hope")
    parser.add_argument("--saves", type=pathlib.Path, help="folder of saves to start with; a copy is used")
    parser.add_argument("--seconds", type=float, default=600, help="give up after this long (default 600)")
    parser.add_argument("--settle", type=float, default=25, help="seconds in play before the picture (default 25)")
    arguments = parser.parse_args()
    name = f"{arguments.package.suffix[1:].lower()}-{arguments.title}"
    FOLDER.mkdir(parents=True, exist_ok=True)
    run = package_run.PackageRun(arguments.package.resolve(), arguments.title, FOLDER / name, name,
                                 arguments.seconds + arguments.settle + 60, arguments.saves)
    try:
        play(run, arguments.title, time.monotonic() + arguments.seconds)
        time.sleep(arguments.settle)
        picture = package_run.ask("/frame")
        if run.ended() or not picture:
            raise SystemExit(f"the game ended in play; its log: {run.log}")
        file = FOLDER / f"{name}.bmp"
        file.write_bytes(picture)
        print(f"in play; look at {file}")
    finally:
        run.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())

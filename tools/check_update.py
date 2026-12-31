"""Checks that a package replaces itself with the newest release from GitHub and that the new version starts.

Give it an older version's package. Releases before 0.6.0 have no /update command, so build one that says it is older and
carries the release keys: tools/build_appimage.py or build_windows_zip.py with --test-version 0.4.0 --output <package>.
An AppImage runs hidden, a ZIP under Wine, both from a copy. Exits 0 once the new version is at Sparks of Hope's main menu;
the log stays in scratch/update-check/ or scratch/wine/, the copy goes.
"""

import argparse
import pathlib
import sys
import time

import package_run
import settings

FOLDER = settings.ROOT / "scratch/update-check"


def update(until: float) -> str:
    """Takes each step the "Updates" card would, until the game has closed for the new version; returns that one's number."""
    looked = False
    told = None
    newest = ""
    while time.monotonic() < until:
        answer = package_run.ask("/update")
        if answer:
            step, name, description = answer.decode().split("\n", 2)
            if answer != told:
                print(f"{step}: {name}: {description.strip()}", flush=True)
                told = answer
            if step in ("Install", "Restart") or (step == "Check now" and not looked):
                looked = True
                newest = name.split()[0] if step == "Install" else newest
                package_run.ask("/update?next")
            elif step in ("Check now", "Check again"):
                raise SystemExit("the package does not update itself")
            if step == "Restart":
                while package_run.state() is not None and time.monotonic() < until:
                    time.sleep(0.2)
                return newest
        time.sleep(1)
    raise SystemExit("the update did not finish in time")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("package", type=pathlib.Path, help="the older AppImage or Windows ZIP")
    parser.add_argument("--seconds", type=float, default=900, help="give up after this long (default 900)")
    arguments = parser.parse_args()
    FOLDER.mkdir(parents=True, exist_ok=True)
    until = time.monotonic() + arguments.seconds
    run = package_run.PackageRun(arguments.package.resolve(), "sparks-of-hope", FOLDER / "copy", "update-check",
                                 arguments.seconds)
    try:
        while package_run.state() is None:
            if run.ended() or time.monotonic() > until:
                raise SystemExit("the package did not start")
            time.sleep(1)
        before = run.program.read_bytes()
        newest = update(until)
        while (state := package_run.state()) != "main menu":
            if time.monotonic() > until:
                raise SystemExit(f"{newest} started but did not reach the main menu: {state}")
            time.sleep(1)
        if run.program.read_bytes() == before:
            raise SystemExit("the same program came back")
        print(f"the package replaced itself with {newest}, which is at the main menu")
    finally:
        run.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())

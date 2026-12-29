"""Checks that a package replaces itself with the newest release from GitHub and that the new version starts.

Give it an older version's package. Releases before 0.6.0 have no /update command, so build one that says it is older and
carries the release keys: tools/build_appimage.py or build_windows_zip.py with --test-version 0.4.0 --output <package>.
An AppImage runs hidden, a ZIP under Wine, both from a copy. Exits 0 once the new version is at Sparks of Hope's main menu;
the log stays in scratch/update-check/ or scratch/wine/, the copy goes.
"""

import argparse
import pathlib
import shutil
import subprocess
import sys
import time
import urllib.request
import zipfile

import run_hidden
import run_wine
import settings

FOLDER = settings.ROOT / "scratch/update-check"
NAME = "update-check"


def ask(path: str) -> str | None:
    """The control channel's answer; None while no game is listening, or from a version that does not know the path."""
    try:
        with urllib.request.urlopen(f"http://127.0.0.1:{run_hidden.CONTROL_PORT}{path}", timeout=5) as answer:
            return answer.read().decode()
    except OSError:
        return None


def start(package: pathlib.Path, copy: pathlib.Path, seconds: float) -> tuple[subprocess.Popen, pathlib.Path]:
    """Starts a copy of the package with saves and settings of its own; returns its process and its program."""
    environment = settings.read_settings() | {"SPARKS_HIDDEN": "1", "SPARKS_TITLE": "sparks-of-hope",
                                              "SPARKS_SAVE_FOLDER": str(copy / "data/saves"),
                                              "SPARKS_CONTROL_PORT": run_hidden.CONTROL_PORT}
    (copy / "data/saves").mkdir(parents=True)
    if package.suffix == ".zip":
        with zipfile.ZipFile(package) as files:
            files.extractall(copy / "program")
        command = [sys.executable, settings.ROOT / "tools/run_wine.py", "--name", NAME, "--build", copy / "program",
                   "--seconds", str(seconds)]
        return subprocess.Popen(command, env=environment), run_wine.PROGRAMS / NAME / next((copy / "program").glob("*.exe")).name
    program = pathlib.Path(shutil.copy2(package, copy))
    with (FOLDER / "linux.log").open("wb") as output:
        return subprocess.Popen([program], env=environment, stdout=output, stderr=output), program


def update(until: float) -> str:
    """Takes each step the "Updates" card would, until the game has closed for the new version; returns that one's number."""
    looked = False
    told = newest = ""
    while time.monotonic() < until:
        answer = ask("/update")
        if answer:
            step, name, description = answer.split("\n", 2)
            if answer != told:
                print(f"{step}: {name}: {description.strip()}", flush=True)
                told = answer
            if step in ("Install", "Restart") or (step == "Check now" and not looked):
                looked = True
                newest = name.split()[0] if step == "Install" else newest
                ask("/update?next")
            elif step in ("Check now", "Check again"):
                raise SystemExit("the package does not update itself")
            if step == "Restart":
                while ask("/state") is not None and time.monotonic() < until:
                    time.sleep(0.2)
                return newest
        time.sleep(1)
    raise SystemExit("the update did not finish in time")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("package", type=pathlib.Path, help="the older AppImage or Windows ZIP")
    parser.add_argument("--seconds", type=float, default=900, help="give up after this long (default 900)")
    arguments = parser.parse_args()
    if ask("/state") is not None:
        raise SystemExit(f"a game is already running on port {run_hidden.CONTROL_PORT}")
    copy = FOLDER / "copy"
    shutil.rmtree(copy, ignore_errors=True)
    copy.mkdir(parents=True)
    until = time.monotonic() + arguments.seconds
    process, program = start(arguments.package.resolve(), copy, arguments.seconds)
    try:
        while ask("/state") is None:
            if process.poll() is not None or time.monotonic() > until:
                raise SystemExit("the package did not start")
            time.sleep(1)
        before = program.read_bytes()
        newest = update(until)
        while (state := ask("/state")) is None or state.strip() != "main menu":
            if time.monotonic() > until:
                raise SystemExit(f"{newest} started but did not reach the main menu: {state}")
            time.sleep(1)
        if program.read_bytes() == before:
            raise SystemExit("the same program came back")
        print(f"the package replaced itself with {newest}, which is at the main menu")
    finally:
        ask("/quit")
        closing = time.monotonic() + 60
        while ask("/state") is not None and time.monotonic() < closing:  # the new version is no child of this process
            time.sleep(1)
        try:
            process.wait(60)
        except subprocess.TimeoutExpired:
            process.terminate()
            process.wait()
        shutil.rmtree(copy)
        shutil.rmtree(run_wine.PROGRAMS / NAME, ignore_errors=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())

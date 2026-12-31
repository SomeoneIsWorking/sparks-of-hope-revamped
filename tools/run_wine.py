"""Runs the Windows program under Wine, unseen, for a limited time, and leaves its log in scratch/wine/.

The program runs as the Windows user Łukasz from a copy of its folder in "Łukasz's games", so names outside the Western
code page are tried each time. Wine gets an installation and a home folder of its own under build/wine, never the
player's. The display is a headless gamescope's. While it runs, control port 7391 answers, as with run_hidden.py.
"""

import argparse
import contextlib
import os
import pathlib
import shutil
import subprocess
import sys
from collections.abc import Iterator

import run_hidden
import settings

USER = "Łukasz"
WINE = settings.ROOT / "build/wine"
PROGRAMS = WINE / f"{USER}'s games"
LOGS = settings.ROOT / "scratch/wine"
#: Wine's menu entries and its offers to download .NET and a browser.
NOT_NEEDED = "winemenubuilder.exe=d;mscoree=d;mshtml=d"
#: Every Windows has this one; Wine keeps its own copy outside the installation's folder of fonts.
FONT = pathlib.Path("/usr/share/wine/fonts/arial.ttf")
#: A headless display of its own, so nothing opens on the desktop. It stays while any program runs, such as a new version
#: that an update started.
DISPLAY = ("gamescope", "--backend", "headless", "-W", "1280", "-H", "720", "--",
           "sh", "-c", 'wine "$0" "$@"; wineserver -w')


def environment() -> dict[str, str]:
    """This process's environment for the Windows user, without the desktop's display."""
    values = dict(os.environ)
    for name in ("DISPLAY", "WAYLAND_DISPLAY"):
        values.pop(name, None)
    home = WINE / "home"
    home.mkdir(parents=True, exist_ok=True)
    return values | {"WINEPREFIX": str(WINE / "prefix"), "USER": USER, "LOGNAME": USER, "HOME": str(home),
                     "LANG": "en_US.UTF-8", "WINEDEBUG": "-all", "WINEDLLOVERRIDES": NOT_NEEDED}


def windows_folders(values: dict[str, str]) -> dict[str, str]:
    """The settings with this machine's folders named as Windows names them: on Wine's drive Z, parted by ";"."""
    return {name: ";".join(f"Z:{folder}" for folder in value.split(":"))
            if name.startswith("SPARKS_") and name.endswith("_FOLDER") and value.startswith("/") else value
            for name, value in values.items()}


@contextlib.contextmanager
def installation(values: dict[str, str]) -> Iterator[None]:
    """The Windows installation, made once; its server ends with the run."""
    if not shutil.which("wine") or not shutil.which("gamescope") or not FONT.exists():
        raise SystemExit("install Wine, its fonts and gamescope: sudo dnf install wine wine-arial-winefonts gamescope")
    try:
        if not (WINE / "prefix/system.reg").exists():
            subprocess.run(["wine", "wineboot", "--init"], env=values, check=True)
        shutil.copy2(FONT, WINE / "prefix/drive_c/windows/Fonts")
        yield
    finally:
        for step in ("-k", "-w"):
            subprocess.run(["wineserver", step], env=values, check=False)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--seconds", type=float, default=60, help="stop the run after this long (default 60)")
    parser.add_argument("--debug", default="", help="log channels to turn on, such as ipc,nvn")
    parser.add_argument("--build", default="build/windows", help="folder with the program and its DLLs")
    parser.add_argument("--name", default="run", help="name of the log in scratch/wine/")
    parser.add_argument("--shown", action="store_true", help="open the window, in the headless display, as for a player")
    parser.add_argument("arguments", nargs="*", help="arguments for the program, after --")
    options = parser.parse_args()

    folder = PROGRAMS / options.name
    folder.mkdir(parents=True, exist_ok=True)
    source = settings.ROOT / options.build
    program = next(source.glob("*.exe"))
    for file in (program, *source.glob("*.dll")):
        shutil.copy2(file, folder)
    shutil.copytree(source / "needed", folder / "needed", dirs_exist_ok=True)
    LOGS.mkdir(parents=True, exist_ok=True)
    log = LOGS / f"{options.name}.log"
    values = environment() | {"SPARKS_LUCENT_DEBUG": options.debug}
    if not options.shown:
        saves = LOGS / "saves"
        saves.mkdir(exist_ok=True)
        values = settings.read_settings() | values | {"SPARKS_HIDDEN": "1"}
        values.setdefault("SPARKS_SAVE_FOLDER", str(saves))
    values.setdefault("SPARKS_CONTROL_PORT", run_hidden.CONTROL_PORT)
    values = {name: value for name, value in windows_folders(values).items() if value}
    with installation(values), log.open("wb") as output:
        process = subprocess.Popen([*DISPLAY, folder / program.name, *options.arguments],
                                   cwd=folder, env=values, stdout=output, stderr=output)
        if run_hidden.wait_running(process, options.seconds):
            ending = f"exited with {process.returncode}"
        else:
            process.terminate()
            process.wait()
            ending = f"stopped after {options.seconds:g} s"
    print(f"{log}: {ending}")
    return 0


if __name__ == "__main__":
    sys.exit(main())

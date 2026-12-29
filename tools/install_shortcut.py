"""Installs this machine's "Sparks of Hope (test)" entry in the menu and on the desktop.

It starts bootstrap.py --built: the newest build already made. The icon comes from the player's own packages, named in
.env, and stays on this machine. Run it again after changing the launcher. Prints what it wrote.
"""

import argparse
import os
import pathlib
import shlex
import shutil
import subprocess
import sys
import tempfile

import opensu_keys
import settings

NAME = "sparks-of-hope-revamped"
SHARE = pathlib.Path.home() / ".local/share"
ICON = SHARE / f"icons/{NAME}.png"
ENTRIES = (SHARE / f"applications/{NAME}.desktop", pathlib.Path.home() / f"Desktop/{NAME}.desktop")
PACKAGE_TOOL = settings.ROOT / "external/switchport/managed/packagetool"


def write_icon() -> None:
    chosen = settings.read_settings()
    packages = sorted(p for p in pathlib.Path(chosen["SPARKS_GAME_FOLDER"].split(os.pathsep)[0]).iterdir() if p.suffix in (".xci", ".nsp"))
    scratch = settings.ROOT / "scratch"
    scratch.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=scratch) as folder:
        subprocess.run(
            ["dotnet", "run", "--project", PACKAGE_TOOL, "--", "exefs",
             pathlib.Path(chosen["SPARKS_KEY_FOLDER"]) / "prod.keys", folder, *packages],
            check=True, stdout=subprocess.DEVNULL)
        picture = next((pathlib.Path(folder) / "control").glob("icon_*.dat"))
        ICON.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(["magick", f"jpeg:{picture}", ICON], check=True)


def write_entries(uv: str) -> None:
    command = [uv, "run", "--frozen", "--project", str(settings.ROOT), "python", str(settings.ROOT / "bootstrap.py")]
    text = "\n".join([
        "[Desktop Entry]", "Type=Application", "Name=Sparks of Hope (test)",
        "Comment=The PC port of Mario + Rabbids Sparks of Hope, newest build", f"Exec={shlex.join([*command, '--built'])}",
        f"Path={settings.ROOT}", f"Icon={ICON}", "Categories=Game;", "Terminal=false", *opensu_keys.lines(), ""])
    for entry in ENTRIES:
        entry.parent.mkdir(parents=True, exist_ok=True)
        entry.write_text(text)
        entry.chmod(0o755)
        subprocess.run(["desktop-file-validate", entry], check=True)
        print(entry)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.parse_args()
    uv = shutil.which("uv")
    if uv is None:
        raise SystemExit("uv is missing: https://docs.astral.sh/uv/getting-started/installation/")
    write_icon()
    write_entries(uv)
    return 0


if __name__ == "__main__":
    sys.exit(main())

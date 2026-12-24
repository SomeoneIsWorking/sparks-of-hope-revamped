"""Builds the game's program for playing, from the pinned submodules, into build/player.

Fetches the submodules, publishes switchport's .NET libraries when their sources changed, then compiles. An
unchanged rebuild compiles nothing. Needs about 2.5 GB of free memory the first time.
"""

import argparse
import pathlib
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/player"
PROGRAM = BUILD / "sparks-of-hope"
SWITCHPORT = ROOT / "external/switchport"
MANAGED_SOURCES = ("managed", "external/libhac", "external/ryujinx-shader")
PROGRAMS = ("git", "cmake", "ninja", "clang", "clang++", "ccache", "dotnet", "pkg-config")
LIBRARIES = ("sdl3", "vulkan", "freetype2")
INSTALL = {
    "dnf": "sudo dnf install git cmake ninja-build clang ccache dotnet-sdk-10.0 pkgconf SDL3-devel vulkan-loader-devel freetype-devel",
    "apt": "sudo apt install git cmake ninja-build clang ccache dotnet-sdk-10.0 pkg-config libsdl3-dev libvulkan-dev libfreetype-dev",
    "pacman": "sudo pacman -S git cmake ninja clang ccache dotnet-sdk pkgconf sdl3 vulkan-headers vulkan-icd-loader freetype2",
}


def check_tools() -> None:
    missing = [name for name in PROGRAMS if shutil.which(name) is None]
    if "pkg-config" not in missing:
        missing += [name for name in LIBRARIES if subprocess.run(["pkg-config", "--exists", name], check=False).returncode]
    if missing:
        command = next((line for tool, line in INSTALL.items() if shutil.which(tool)), "install them with the system's packages")
        raise SystemExit(f"missing: {', '.join(missing)}\n{command}")


def publish_managed(runtime: str = "linux-x64") -> None:
    """Publishes the .NET libraries for the system unless the ones there come from the same revisions."""
    revisions = subprocess.run(
        ["git", "-C", SWITCHPORT, "rev-parse", *(f"HEAD:{source}" for source in MANAGED_SOURCES)],
        check=True, capture_output=True, text=True).stdout
    stamp = SWITCHPORT / f"build/managed/revisions-{runtime}"
    if stamp.exists() and stamp.read_text() == revisions:
        return
    subprocess.run([sys.executable, SWITCHPORT / "tools/build_managed.py", "--runtime", runtime], check=True)
    stamp.write_text(revisions)


def build(jobs: int | None = None) -> pathlib.Path:
    check_tools()
    subprocess.run(["git", "-C", ROOT, "submodule", "update", "--init", "--recursive"], check=True)
    publish_managed()
    subprocess.run(
        ["cmake", "-S", ROOT, "-B", BUILD, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=RelWithDebInfo",
         "-DCMAKE_C_COMPILER=clang", "-DCMAKE_CXX_COMPILER=clang++",
         "-DCMAKE_C_COMPILER_LAUNCHER=ccache", "-DCMAKE_CXX_COMPILER_LAUNCHER=ccache"], check=True)
    subprocess.run(["cmake", "--build", BUILD, *(["--parallel", str(jobs)] if jobs else [])], check=True)
    return PROGRAM


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--jobs", type=int, help="compile this many files at once (default: Ninja's choice)")
    print(build(parser.parse_args().jobs))
    return 0


if __name__ == "__main__":
    sys.exit(main())

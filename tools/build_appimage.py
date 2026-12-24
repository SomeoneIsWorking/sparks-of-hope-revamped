"""Builds the Linux package, build/release/Sparks_of_Hope_Revamped-x86_64.AppImage, with its .zsync beside it.

It is compiled against Ubuntu 22.04's libraries, so it starts on systems with glibc 2.35 or newer. No game file or key
goes into it: every file of the package is checked for them, for the glibc it needs, for other libraries and for paths of
this machine. The package carries the release's two public keys unless --test-key names another, for a trial of the updater.
"""

import hashlib
import os
import pathlib
import re
import shutil
import subprocess
import sys
import urllib.request

import package_parts
import player_build
from package_parts import PROGRAM, ROOT

BUILD = ROOT / "build/linux"
APPDIR = ROOT / "build/appimage/AppDir"
FETCHED = ROOT / "env-assets/packaging"
ASSET = "Sparks_of_Hope_Revamped-x86_64.AppImage"
APP = "io.github.SomeoneIsWorking.sparks-of-hope-revamped"
UPDATES = f"gh-releases-zsync|SomeoneIsWorking|sparks-of-hope-revamped|latest|{ASSET}.zsync"
LIBRARIES = ("SDL3", "freetype", "vulkan-headers")
BESIDE_LIBRARIES = ("-DCMAKE_BUILD_WITH_INSTALL_RPATH=ON", "-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib")
GLIBC = (2, 35)
OF_THE_SYSTEM = {"libc.so.6", "libm.so.6", "libgcc_s.so.1", "ld-linux-x86-64.so.2"}
APPIMAGETOOL = ("https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage",
                "ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0")
RUNTIME = ("https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64",
           "2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d")


def fetch(address: str, digest: str) -> pathlib.Path:
    """A pinned tool, downloaded once."""
    file = FETCHED / address.rsplit("/", 1)[-1]
    if not file.exists():
        FETCHED.mkdir(parents=True, exist_ok=True)
        with urllib.request.urlopen(address, timeout=60) as answer:
            content = answer.read()
        if hashlib.sha256(content).hexdigest() != digest:
            raise SystemExit(f"{address} is not the pinned file")
        file.write_bytes(content)
        file.chmod(0o755)
    return file


def stage(definitions: list[str], switchport: pathlib.Path) -> None:
    if APPDIR.exists():
        shutil.rmtree(APPDIR)
    prefix = package_parts.defined(definitions, "CMAKE_PREFIX_PATH")
    strip = package_parts.defined(definitions, "LLVM_MINGW_ROOT") / "bin/llvm-strip"
    files = {BUILD / PROGRAM: f"usr/bin/{PROGRAM}", prefix / "lib/libSDL3.so.0": "usr/lib/libSDL3.so.0"}
    files |= {switchport / f"build/managed/lib/{name}": f"usr/lib/{name}"
              for name in ("switchport_packages.so", "switchport_shaders.so")}
    for source, target in files.items():
        place = APPDIR / target
        place.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run([strip, "--strip-unneeded", "-o", place, source], check=True)
        place.chmod(0o755)
    others = {"recomplauncher.json": "recomplauncher.json",
              "packaging/icon.svg": f"{APP}.svg", f"packaging/{APP}.appdata.xml": f"usr/share/metainfo/{APP}.appdata.xml"}
    for source, target in others.items():
        place = APPDIR / target
        place.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / source, place)
    package_parts.copy_licences(APPDIR / "usr/share/licenses", BUILD, definitions)
    package_parts.copy_lists(APPDIR / "usr/bin")
    shutil.copyfile(ROOT / "packaging/icon.svg", APPDIR / ".DirIcon")
    for target in (f"{APP}.desktop", f"usr/share/applications/{APP}.desktop"):
        (APPDIR / target).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / f"packaging/{APP}.desktop", APPDIR / target)
    (APPDIR / "AppRun").symlink_to(f"usr/bin/{PROGRAM}")


def check_program(file: pathlib.Path, own: set[str]) -> None:
    """Refuses a program that would not start on another system."""
    needs = subprocess.run(["readelf", "--wide", "-d", "-V", file], check=True, capture_output=True, text=True).stdout
    versions = [(int(a), int(b)) for a, b in re.findall(r"Name: GLIBC_(\d+)\.(\d+)", needs)]
    if max(versions, default=(0, 0)) > GLIBC:
        raise SystemExit(f"{file.name} needs glibc {max(versions)}")
    if other := set(re.findall(r"\(NEEDED\).*\[(.*)\]", needs)) - OF_THE_SYSTEM - own:
        raise SystemExit(f"{file.name} needs {', '.join(sorted(other))}")


def check_programs(folder: pathlib.Path) -> None:
    files = [file for file in folder.rglob("*") if file.is_file() and not file.is_symlink()]
    own = {file.name for file in files}
    for file in files:
        if file.read_bytes().startswith(b"\x7fELF"):
            check_program(file, own)


def pack(output: pathlib.Path) -> None:
    tool, runtime = fetch(*APPIMAGETOOL), fetch(*RUNTIME)
    output.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([tool, "--runtime-file", runtime, "-u", UPDATES, APPDIR, output], check=True, cwd=output.parent,
                   env=os.environ | {"APPIMAGE_EXTRACT_AND_RUN": "1", "ARCH": "x86_64"})
    if not output.with_name(output.name + ".zsync").exists():
        raise SystemExit("appimagetool wrote no .zsync file: install zsync")


def main() -> int:
    arguments = package_parts.read_arguments(__doc__, ASSET)
    player_build.publish_managed()
    definitions = package_parts.provision("linux-release", LIBRARIES)
    package_parts.compile_program(BUILD, [*definitions, *BESIDE_LIBRARIES], arguments)
    stage(definitions, arguments.switchport)
    check_programs(APPDIR)
    package_parts.check(APPDIR, APPDIR / f"usr/bin/{PROGRAM}", arguments)
    pack(arguments.output.resolve())
    print(arguments.output)
    return 0


if __name__ == "__main__":
    sys.exit(main())

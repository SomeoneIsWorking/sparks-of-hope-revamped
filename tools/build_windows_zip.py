"""Builds the Windows package, build/release/Sparks_of_Hope_Revamped-windows-x86_64.zip, on Linux.

It needs nothing but Windows 10 or newer and the graphics card's Vulkan driver. No game file or key goes into it: every file
of the package is checked for them, for libraries that are not part of Windows and for paths of this machine. The package
carries the release's two public keys unless --test-key names another, for a trial of the updater.
Needs Microsoft's libraries from xwin, see external/switchport/tools/build_managed.py --help.
"""

import pathlib
import shutil
import subprocess
import sys
import zipfile

import package_parts
import player_build
from package_parts import ROOT

BUILD = ROOT / "build/windows-release"
FOLDER = ROOT / "build/windows-zip"
ASSET = "Sparks_of_Hope_Revamped-windows-x86_64.zip"
PROGRAM = "Sparks of Hope Revamped.exe"
LIBRARIES = ("SDL3", "freetype", "zlib", "vulkan-headers")
EARLIEST = (1980, 1, 1, 0, 0, 0)
EXECUTABLE, PLAIN = 0o755, 0o644

sys.path.insert(0, str(package_parts.TARGET_PLATFORM))

from target_platform import windows_imports  # noqa: E402


def stage(definitions: list[str]) -> pathlib.Path:
    """The package's files in FOLDER; returns the program."""
    if FOLDER.exists():
        shutil.rmtree(FOLDER)
    package_parts.copy_licences(FOLDER / "licenses", BUILD, definitions)
    toolchain = package_parts.defined(definitions, "LLVM_MINGW_ROOT")
    programs = {BUILD / f"{package_parts.PROGRAM}.exe": PROGRAM} | {file: file.name for file in BUILD.glob("*.dll")}
    for source, name in programs.items():
        subprocess.run([toolchain / "bin/llvm-strip", "--strip-unneeded", "-o", FOLDER / name, source], check=True)
        windows_imports.audit(FOLDER / name, toolchain, programs.values())
    shutil.copyfile(ROOT / "recomplauncher.json", FOLDER / "recomplauncher.json")
    package_parts.copy_lists(FOLDER)
    return FOLDER / PROGRAM


def pack(output: pathlib.Path) -> None:
    output.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as package:
        for file in sorted(path for path in FOLDER.rglob("*") if path.is_file()):
            entry = zipfile.ZipInfo(str(file.relative_to(FOLDER)), EARLIEST)
            entry.compress_type = zipfile.ZIP_DEFLATED
            entry.external_attr = (EXECUTABLE if file.suffix in (".exe", ".dll") else PLAIN) << 16
            package.writestr(entry, file.read_bytes())


def main() -> int:
    arguments = package_parts.read_arguments(__doc__, ASSET)
    player_build.publish_managed("win-x64")
    definitions = package_parts.provision("windows", LIBRARIES)
    package_parts.compile_program(BUILD, definitions, arguments)
    package_parts.check(FOLDER, stage(definitions), arguments)
    pack(arguments.output.resolve())
    print(arguments.output)
    return 0


if __name__ == "__main__":
    sys.exit(main())

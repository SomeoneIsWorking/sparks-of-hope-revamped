"""Builds the Linux package, build/release/Sparks_of_Hope_Revamped-x86_64.AppImage, with its .zsync beside it.

It is compiled against Ubuntu 22.04's libraries, so it starts on systems with glibc 2.35 or newer. No game file or key
goes into it: every file of the package is checked for them, for the glibc it needs, for other libraries and for paths of
this machine. The package carries the release's two public keys unless --test-key names another, for a trial of the updater.
"""

import argparse
import hashlib
import os
import pathlib
import re
import shutil
import subprocess
import sys
import urllib.request

import player_build

ROOT = pathlib.Path(__file__).resolve().parent.parent
BUILD = ROOT / "build/linux"
APPDIR = ROOT / "build/appimage/AppDir"
PACKAGES = ROOT / "build/release"
FETCHED = ROOT / "env-assets/packaging"
ASSET = "Sparks_of_Hope_Revamped-x86_64.AppImage"
APP = "io.github.SomeoneIsWorking.sparks-of-hope-revamped"
PROGRAM = "sparks-of-hope"
UPDATES = f"gh-releases-zsync|SomeoneIsWorking|sparks-of-hope-revamped|latest|{ASSET}.zsync"
TARGET_PLATFORM = ROOT / "external/target-platform"
LIBRARIES = ("SDL3", "freetype", "vulkan-headers")
GLIBC = (2, 35)
OF_THE_SYSTEM = {"libc.so.6", "libm.so.6", "libgcc_s.so.1", "ld-linux-x86-64.so.2"}
APPIMAGETOOL = ("https://github.com/AppImage/appimagetool/releases/download/1.9.1/appimagetool-x86_64.AppImage",
                "ed4ce84f0d9caff66f50bcca6ff6f35aae54ce8135408b3fa33abfc3cb384eb0")
RUNTIME = ("https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64",
           "2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d")
KEY = re.compile(rb"RW[A-Za-z0-9+/]{54}")
GAME_SUFFIXES = {".xci", ".nsp", ".nca", ".keys", ".nso", ".tik"}
SWITCHPORT = "external/switchport/external"
LICENCES = {
    "sparks-of-hope-revamped": "LICENSE", "switchport": "external/switchport/LICENSE",
    "dynarmic": f"{SWITCHPORT}/dynarmic/LICENSE.txt", "fmt": f"{SWITCHPORT}/dynarmic/externals/fmt/LICENSE",
    "mcl": f"{SWITCHPORT}/dynarmic/externals/mcl/LICENSE", "robin-map": f"{SWITCHPORT}/dynarmic/externals/robin-map/LICENSE",
    "zydis": f"{SWITCHPORT}/dynarmic/externals/zydis/LICENSE", "zycore": f"{SWITCHPORT}/dynarmic/externals/zycore/LICENSE",
    "boost": f"{SWITCHPORT}/boost/LICENSE_1_0.txt", "opus": f"{SWITCHPORT}/opus/COPYING",
    "astc-encoder": f"{SWITCHPORT}/astc-encoder/LICENSE.txt", "volk": f"{SWITCHPORT}/volk/LICENSE.md",
    "vulkan-memory-allocator": f"{SWITCHPORT}/vma/LICENSE.txt", "libhac-reader": f"{SWITCHPORT}/libhac/LICENSE",
    "ryujinx-shader": f"{SWITCHPORT}/ryujinx-shader/LICENSE.txt", "RmlUi": "external/RmlUi/LICENSE.txt",
    "RmlUi-containers": "external/RmlUi/Include/RmlUi/Core/Containers/LICENSE.txt", "setup-ui": "external/setup-ui/LICENSE",
    "self-update": "external/self-update/LICENSE", "port-assets": "external/port-assets/LICENSE",
}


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


def provision() -> list[str]:
    """The compiler, Ubuntu's libraries and the pinned ones, as definitions for CMake."""
    command = [sys.executable, "-m", "target_platform", "provision", "linux-release"]
    for library in LIBRARIES:
        command += ["--library", library]
    return subprocess.run(command, check=True, stdout=subprocess.PIPE, text=True,
                          env=os.environ | {"PYTHONPATH": str(TARGET_PLATFORM)}).stdout.splitlines()


def defined(definitions: list[str], name: str) -> pathlib.Path:
    return pathlib.Path(next(entry for entry in definitions if entry.startswith(f"-D{name}=")).split("=", 1)[1])


def compile_program(definitions: list[str], arguments: argparse.Namespace) -> None:
    (BUILD / "CMakeCache.txt").unlink(missing_ok=True)  # it remembers a trial's key and earlier libraries
    hidden = f"-ffile-prefix-map={ROOT}=. -ffile-prefix-map={defined(definitions, 'CMAKE_PREFIX_PATH')}=libraries"
    subprocess.run(
        ["cmake", "-S", ROOT, "-B", BUILD, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release", *definitions,
         "-DCMAKE_C_COMPILER_LAUNCHER=ccache", "-DCMAKE_CXX_COMPILER_LAUNCHER=ccache",
         "-DCMAKE_BUILD_WITH_INSTALL_RPATH=ON", "-DCMAKE_INSTALL_RPATH=$ORIGIN/../lib", "-DSPARKS_RELEASE_BUILD=ON",
         f"-DSWITCHPORT_DIR={arguments.switchport}",
         f"-DSPARKS_TEST_VERSION={arguments.test_version}", f"-DSPARKS_TEST_KEY={arguments.test_key}"], check=True,
        env=os.environ | {"CFLAGS": hidden, "CXXFLAGS": hidden})  # beside the toolchain file's own
    subprocess.run(["cmake", "--build", BUILD, *(["--parallel", str(arguments.jobs)] if arguments.jobs else [])], check=True)


def stage(definitions: list[str], switchport: pathlib.Path) -> None:
    if APPDIR.exists():
        shutil.rmtree(APPDIR)
    prefix = defined(definitions, "CMAKE_PREFIX_PATH")
    strip = defined(definitions, "LLVM_MINGW_ROOT") / "bin/llvm-strip"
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
    others |= {path: f"usr/share/licenses/{name}.txt" for name, path in LICENCES.items()}
    for source, target in others.items():
        place = APPDIR / target
        place.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / source, place)
    shutil.copytree(prefix / "share/licenses", APPDIR / "usr/share/licenses/libraries")
    lucent = next(BUILD.glob("_deps/lucent-src/LICENSE*"))
    shutil.copyfile(lucent, APPDIR / "usr/share/licenses/lucent.txt")
    dotnet = pathlib.Path(shutil.which("dotnet")).resolve().parent
    for name in ("LICENSE.txt", "ThirdPartyNotices.txt"):
        shutil.copyfile(dotnet / name, APPDIR / f"usr/share/licenses/dotnet-runtime-{name}")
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


def check(folder: pathlib.Path, test_key: str, version: str) -> None:
    files = [file for file in folder.rglob("*") if file.is_file() and not file.is_symlink()]
    own = {file.name for file in files}
    for file in files:
        content = file.read_bytes()
        if file.suffix in GAME_SUFFIXES:
            raise SystemExit(f"{file} must not be in a package")
        if str(pathlib.Path.home()).encode() in content:
            raise SystemExit(f"{file} names a folder of this machine")
        if content.startswith(b"\x7fELF"):
            check_program(file, own)
    program = (folder / f"usr/bin/{PROGRAM}").read_bytes()
    keys = set(KEY.findall(program))
    wanted = {test_key.encode()} if test_key else set(KEY.findall((ROOT / "CMakeLists.txt").read_bytes()))
    if keys != wanted or version.encode() not in program:
        raise SystemExit(f"the program has the public keys {keys}, not {wanted}, or not the version {version}")
    print(f"checked {len(files)} files: version {version}, {'a test key' if test_key else 'the release keys'}")


def pack(output: pathlib.Path) -> None:
    tool, runtime = fetch(*APPIMAGETOOL), fetch(*RUNTIME)
    output.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([tool, "--runtime-file", runtime, "-u", UPDATES, APPDIR, output], check=True, cwd=output.parent,
                   env=os.environ | {"APPIMAGE_EXTRACT_AND_RUN": "1", "ARCH": "x86_64"})
    if not output.with_name(output.name + ".zsync").exists():
        raise SystemExit("appimagetool wrote no .zsync file: install zsync")


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--jobs", type=int, help="compile this many files at once (default: Ninja's choice)")
    parser.add_argument("--output", type=pathlib.Path, default=PACKAGES / ASSET, help="the package to write")
    parser.add_argument("--switchport", type=pathlib.Path, default=ROOT / "external/switchport",
                        help="another checkout of switchport, for trials")
    parser.add_argument("--test-version", default="", help="for a trial of the updater: the version the program says it is")
    parser.add_argument("--test-key", default="", help="for a trial of the updater: the only public key it takes")
    arguments = parser.parse_args()
    player_build.publish_managed()
    definitions = provision()
    compile_program(definitions, arguments)
    stage(definitions, arguments.switchport)
    project = (ROOT / "CMakeLists.txt").read_text()
    check(APPDIR, arguments.test_key, arguments.test_version or re.search(r"VERSION (\d+\.\d+\.\d+)", project)[1])
    pack(arguments.output.resolve())
    print(arguments.output)
    return 0


if __name__ == "__main__":
    sys.exit(main())

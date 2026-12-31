"""What the packages for every system share: the compiler and libraries, the build, the licences and the checks.

Not a program: build_appimage.py and build_windows_zip.py use it.
"""

import argparse
import os
import pathlib
import re
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
PACKAGES = ROOT / "build/release"
PROGRAM = "sparks-of-hope"
TARGET_PLATFORM = ROOT / "external/target-platform"
KEY = re.compile(rb"RW[A-Za-z0-9+/]{54}")
GAME_SUFFIXES = {".xci", ".nsp", ".nca", ".keys", ".nso", ".tik"}
SWITCHPORT = "external/switchport/external"
LICENCES = {
    "sparks-of-hope-revamped": "LICENSE", "switchport": "external/switchport/LICENSE",
    "fsr": "external/switchport/src/switchport/nvn/upscaler_shaders/LICENSE.txt",
    "dynarmic": f"{SWITCHPORT}/dynarmic/LICENSE.txt", "fmt": f"{SWITCHPORT}/dynarmic/externals/fmt/LICENSE",
    "mcl": f"{SWITCHPORT}/dynarmic/externals/mcl/LICENSE", "robin-map": f"{SWITCHPORT}/dynarmic/externals/robin-map/LICENSE",
    "zydis": f"{SWITCHPORT}/dynarmic/externals/zydis/LICENSE", "zycore": f"{SWITCHPORT}/dynarmic/externals/zycore/LICENSE",
    "boost": f"{SWITCHPORT}/boost/LICENSE_1_0.txt", "opus": f"{SWITCHPORT}/opus/COPYING",
    "astc-encoder": f"{SWITCHPORT}/astc-encoder/LICENSE.txt", "volk": f"{SWITCHPORT}/volk/LICENSE.md",
    "vulkan-memory-allocator": f"{SWITCHPORT}/vma/LICENSE.txt", "libhac-reader": f"{SWITCHPORT}/libhac/LICENSE",
    "mimalloc": f"{SWITCHPORT}/mimalloc/LICENSE", "ryujinx-shader": f"{SWITCHPORT}/ryujinx-shader/LICENSE.txt", "RmlUi": "external/RmlUi/LICENSE.txt",
    "RmlUi-containers": "external/RmlUi/Include/RmlUi/Core/Containers/LICENSE.txt", "setup-ui": "external/setup-ui/LICENSE",
    "self-update": "external/self-update/LICENSE", "port-assets": "external/port-assets/LICENSE",
    "switch-pico": "external/port-assets/tools/controllers/LICENSE",
    "kenney-input-prompts": "external/port-assets/sets/kenney-xbox/LICENSE.txt",
    "zstd": "external/zstd/LICENSE", "bcdec": "external/bcdec/LICENSE",
}


def read_arguments(description: str, asset: str) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=description, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--jobs", type=int, help="compile this many files at once (default: Ninja's choice)")
    parser.add_argument("--output", type=pathlib.Path, default=PACKAGES / asset, help="the package to write")
    parser.add_argument("--switchport", type=pathlib.Path, default=ROOT / "external/switchport",
                        help="another checkout of switchport, for trials")
    parser.add_argument("--test-version", default="", help="for a trial of the updater: the version the program says it is")
    parser.add_argument("--test-key", default="", help="for a trial of the updater: the only public key it takes")
    return parser.parse_args()


def provision(system: str, libraries: tuple[str, ...]) -> list[str]:
    """The compiler, the system's libraries and the pinned ones, as definitions for CMake."""
    command = [sys.executable, "-m", "target_platform", "provision", system]
    for library in libraries:
        command += ["--library", library]
    return subprocess.run(command, check=True, stdout=subprocess.PIPE, text=True,
                          env=os.environ | {"PYTHONPATH": str(TARGET_PLATFORM)}).stdout.splitlines()


def defined(definitions: list[str], name: str) -> pathlib.Path:
    return pathlib.Path(next(entry for entry in definitions if entry.startswith(f"-D{name}=")).split("=", 1)[1])


def compile_program(build: pathlib.Path, definitions: list[str], arguments: argparse.Namespace) -> None:
    (build / "CMakeCache.txt").unlink(missing_ok=True)  # it remembers a trial's key and earlier libraries
    hidden = f"-ffile-prefix-map={ROOT}=. -ffile-prefix-map={defined(definitions, 'CMAKE_PREFIX_PATH')}=libraries"
    subprocess.run(
        ["cmake", "-S", ROOT, "-B", build, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release", *definitions,
         "-DCMAKE_C_COMPILER_LAUNCHER=ccache", "-DCMAKE_CXX_COMPILER_LAUNCHER=ccache", "-DSPARKS_RELEASE_BUILD=ON",
         f"-DSWITCHPORT_DIR={arguments.switchport}",
         f"-DSPARKS_TEST_VERSION={arguments.test_version}", f"-DSPARKS_TEST_KEY={arguments.test_key}"], check=True,
        env=os.environ | {"CFLAGS": hidden, "CXXFLAGS": hidden})  # beside the toolchain file's own
    subprocess.run(["cmake", "--build", build, *(["--parallel", str(arguments.jobs)] if arguments.jobs else [])], check=True)


def copy_lists(folder: pathlib.Path) -> None:
    """What to translate in advance, beside the program."""
    shutil.copytree(ROOT / "data/needed", folder / "needed")


def copy_licences(folder: pathlib.Path, build: pathlib.Path, definitions: list[str]) -> None:
    folder.mkdir(parents=True)
    for name, path in LICENCES.items():
        shutil.copyfile(ROOT / path, folder / f"{name}.txt")
    shutil.copytree(defined(definitions, "CMAKE_PREFIX_PATH") / "share/licenses", folder / "libraries")
    shutil.copyfile(next(build.glob("_deps/lucent-src/LICENSE*")), folder / "lucent.txt")
    dotnet = pathlib.Path(shutil.which("dotnet")).resolve().parent
    for name in ("LICENSE.txt", "ThirdPartyNotices.txt"):
        shutil.copyfile(dotnet / name, folder / f"dotnet-runtime-{name}")


def check(folder: pathlib.Path, program: pathlib.Path, arguments: argparse.Namespace) -> None:
    """Refuses a package with a game file, a path of this machine, or the wrong version or public keys."""
    files = [file for file in folder.rglob("*") if file.is_file() and not file.is_symlink()]
    for file in files:
        if file.suffix in GAME_SUFFIXES:
            raise SystemExit(f"{file} must not be in a package")
        if str(pathlib.Path.home()).encode() in file.read_bytes():
            raise SystemExit(f"{file} names a folder of this machine")
    project = (ROOT / "CMakeLists.txt").read_text()
    version = arguments.test_version or re.search(r"VERSION (\d+\.\d+\.\d+)", project)[1]
    wanted = {arguments.test_key.encode()} if arguments.test_key else set(KEY.findall(project.encode()))
    content = program.read_bytes()
    if (keys := set(KEY.findall(content))) != wanted or version.encode() not in content:
        raise SystemExit(f"the program has the public keys {keys}, not {wanted}, or not the version {version}")
    print(f"checked {len(files)} files: version {version}, {'a test key' if arguments.test_key else 'the release keys'}")

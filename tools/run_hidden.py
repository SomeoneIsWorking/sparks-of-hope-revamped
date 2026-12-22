"""Runs the built game without a visible window, for a limited time, and leaves its log in scratch/run/.

Prints the log's path, how the run ended and the most memory it used. While it runs, the control port answers
(see src/control_channel.cpp). Settings come from the environment, then from .env.
"""

import argparse
import os
import pathlib
import resource
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent


def read_settings() -> dict[str, str]:
    settings = {}
    file = ROOT / ".env"
    if file.exists():
        for line in file.read_text().splitlines():
            name, separator, value = line.partition("=")
            if separator:
                settings[name.strip()] = value.strip()
    return settings | dict(os.environ)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--seconds", type=float, default=30, help="stop the run after this long (default 30)")
    parser.add_argument("--debug", default="", help="log channels to turn on, such as ipc,nvn")
    parser.add_argument("--build", default="build/agent", help="build tree to run from")
    parser.add_argument("--name", default="run", help="name of the log in scratch/run/")
    arguments = parser.parse_args()

    folder = ROOT / "scratch/run"
    saves = folder / "saves"
    saves.mkdir(parents=True, exist_ok=True)
    log = folder / f"{arguments.name}.log"
    environment = read_settings() | {"SPARKS_HIDDEN": "1", "SPARKS_LUCENT_DEBUG": arguments.debug}
    environment.setdefault("SPARKS_SAVE_FOLDER", str(saves))
    with log.open("wb") as output:
        process = subprocess.Popen([ROOT / arguments.build / "sparks-of-hope"], env=environment, stdout=output, stderr=output)
        try:
            ending = f"exited with {process.wait(arguments.seconds)}"
        except subprocess.TimeoutExpired:
            process.kill()
            process.wait()
            ending = f"stopped after {arguments.seconds:g} s"
    peak = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss // 1024
    print(f"{log}: {ending}, at most {peak} MB")
    return 0


if __name__ == "__main__":
    sys.exit(main())

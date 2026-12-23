"""Runs the built game without a visible window, for a limited time, and leaves its log in scratch/run/.

Prints the log's path, how the run ended and the most memory it used. While it runs, control port 7391 answers
(see src/control_channel.cpp). Settings come from the environment, then from .env.
"""

import argparse
import resource
import subprocess
import sys
import time

import settings

TICK = 0.5
CONTROL_PORT = "7391"


def wait_running(process: subprocess.Popen, seconds: float) -> bool:
    """Waits for the end of the process; False when it ran for `seconds`. Time the whole job was paused does not count."""
    ran = 0.0
    last = time.monotonic()
    while ran < seconds:
        try:
            process.wait(TICK)
            return True
        except subprocess.TimeoutExpired:
            now = time.monotonic()
            ran += min(now - last, 4 * TICK)
            last = now
    return False


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--seconds", type=float, default=30, help="stop the run after this long (default 30)")
    parser.add_argument("--debug", default="", help="log channels to turn on, such as ipc,nvn")
    parser.add_argument("--build", default="build/agent", help="build tree to run from")
    parser.add_argument("--name", default="run", help="name of the log in scratch/run/")
    arguments = parser.parse_args()

    folder = settings.ROOT / "scratch/run"
    saves = folder / "saves"
    saves.mkdir(parents=True, exist_ok=True)
    log = folder / f"{arguments.name}.log"
    environment = settings.read_settings() | {"SPARKS_HIDDEN": "1", "SPARKS_LUCENT_DEBUG": arguments.debug}
    environment.setdefault("SPARKS_SAVE_FOLDER", str(saves))
    environment.setdefault("SPARKS_CONTROL_PORT", CONTROL_PORT)
    with log.open("wb") as output:
        process = subprocess.Popen([settings.ROOT / arguments.build / "sparks-of-hope"], env=environment, stdout=output, stderr=output)
        if wait_running(process, arguments.seconds):
            ending = f"exited with {process.returncode}"
        else:
            process.kill()
            process.wait()
            ending = f"stopped after {arguments.seconds:g} s"
    peak = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss // 1024
    print(f"{log}: {ending}, at most {peak} MB")
    return 0


if __name__ == "__main__":
    sys.exit(main())

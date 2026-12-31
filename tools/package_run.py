"""Starts a release package as a player's own copy starts, for the checks of packages: hidden, from a copy of the package, with
saves and settings of its own and the game's files chosen as the port's setup window keeps them. No SPARKS_* variable names
the files, since the port then behaves in another way than for a player."""

import http.client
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

TITLES = ("sparks-of-hope", "kingdom-battle")


def ask(path: str) -> bytes | None:
    """The control channel's answer; None while no game is listening, or from a version that does not know the path."""
    try:
        with urllib.request.urlopen(f"http://127.0.0.1:{run_hidden.CONTROL_PORT}{path}", timeout=30) as answer:
            return answer.read()
    except (OSError, http.client.HTTPException):  # a game that is closing may break off its answer
        return None


def state() -> str | None:
    answer = ask("/state")
    return None if answer is None else answer.decode().strip()


def chosen_files(title: str, drive: str) -> str:
    """The files.cfg of a player who chose the game's files, for the title among the folders in .env."""
    values = settings.read_settings()
    folder = pathlib.Path(values["SPARKS_GAME_FOLDER"].split(":")[TITLES.index(title)])
    game = next(folder.glob("*.xci"))
    update = next(file for file in folder.glob("*.nsp*") if "(Update)" in file.name)
    keys = pathlib.Path(values["SPARKS_KEY_FOLDER"]) / "prod.keys"
    return f"title={title}\nkeys={drive}{keys}\ngame={drive}{game}\nupdate={drive}{update}\n"


class PackageRun:
    """One run; `folder` is made anew and holds the package's copy and what the game writes, `name` names the log."""

    def __init__(self, package: pathlib.Path, title: str, folder: pathlib.Path, name: str, seconds: float,
                 saves: pathlib.Path | None = None) -> None:
        if state() is not None:
            raise SystemExit(f"a game is already running on port {run_hidden.CONTROL_PORT}")
        self._folder = folder
        self._name = name
        shutil.rmtree(folder, ignore_errors=True)
        kept = folder / "data/saves"
        kept.parent.mkdir(parents=True)
        if saves:
            shutil.copytree(saves, kept)
        else:
            kept.mkdir()
        windows = package.suffix == ".zip"
        (folder / "data/files.cfg").write_text(chosen_files(title, "Z:" if windows else ""))
        environment = settings.read_settings() | {"SPARKS_GAME_FOLDER": "", "SPARKS_KEY_FOLDER": "", "SPARKS_HIDDEN": "1",
                                                  "SPARKS_TITLE": title, "SPARKS_SAVE_FOLDER": str(kept),
                                                  "SPARKS_CONTROL_PORT": run_hidden.CONTROL_PORT}
        if windows:
            with zipfile.ZipFile(package) as files:
                files.extractall(folder / "program")
            self.program = run_wine.PROGRAMS / name / next((folder / "program").glob("*.exe")).name
            self.log = run_wine.LOGS / f"{name}.log"
            command = [sys.executable, settings.ROOT / "tools/run_wine.py", "--name", name, "--build", folder / "program",
                       "--seconds", str(seconds)]
            self._process = subprocess.Popen(command, env=environment)
        else:
            environment = {key: value for key, value in environment.items() if value}
            self.program = pathlib.Path(shutil.copy2(package, folder))
            self.program.chmod(0o755)  # a download is not executable
            self.log = folder.with_suffix(".log")
            with self.log.open("wb") as output:
                self._process = subprocess.Popen([self.program], env=environment, stdout=output, stderr=output)

    def ended(self) -> bool:
        return self._process.poll() is not None

    def close(self) -> None:
        """Ends the game, or the new version that an update started, which is no child of this process."""
        ask("/quit")
        closing = time.monotonic() + 60
        while state() is not None and time.monotonic() < closing:
            time.sleep(1)
        try:
            self._process.wait(60)
        except subprocess.TimeoutExpired:
            self._process.terminate()
            self._process.wait()
        shutil.rmtree(self._folder)
        shutil.rmtree(run_wine.PROGRAMS / self._name, ignore_errors=True)

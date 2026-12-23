"""The settings a run of the game gets: .env, with the environment before it."""

import os
import pathlib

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

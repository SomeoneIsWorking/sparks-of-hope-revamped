"""What the menu entries tell openSU about the games in the program, read from the package's own entry."""

import settings

PACKAGE_ENTRY = settings.ROOT / "packaging/io.github.SomeoneIsWorking.sparks-of-hope-revamped.desktop"


def lines() -> list[str]:
    return [line for line in PACKAGE_ENTRY.read_text().splitlines() if line.startswith("X-OpenSU-")]

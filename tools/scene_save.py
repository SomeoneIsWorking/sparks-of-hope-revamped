"""Makes a saved game that starts in a chosen scene, from another saved game, for tests of heavy scenes.

Copies a folder of saves and changes the copy: the world and the place in it, or the battle that was going on. Prints what the
new save starts with. Use the copy as SPARKS_SAVE_FOLDER; the player's own saves are never written.
"""

import argparse
import json
import pathlib
import shutil
import struct
import zlib

SLOT = "SHK_SaveFile0_Auto_Slot.SAVE"
COMBAT = 1


def read(path: pathlib.Path) -> dict:
    raw = path.read_bytes()
    return json.loads(zlib.decompress(raw[4:]))


def write(path: pathlib.Path, save: dict) -> None:
    text = json.dumps(save, indent="\t").replace("\n", "\r\n").encode()
    path.write_bytes(struct.pack("<I", len(text)) + zlib.compress(text, 9))


def flow_of(save: dict) -> dict:
    return next(each for each in save["myElements"] if each["myNamespace"] == "StoryGameFlow")["myData"]


def change(save: dict, arguments: argparse.Namespace) -> None:
    tracker = flow_of(save)["WorldCrossingTracker"]
    start = tracker["startupWorldData"]
    if arguments.world:
        start["myWorldUID"] = arguments.world.upper()
    if arguments.connection:
        start["LevelConnection"] = arguments.connection.upper()
    if arguments.explore:
        tracker["startupGameMode"] = 0
        start.pop("LayeredBattleCreationParams", None)
        start.pop("myRevisitBattle", None)
    if arguments.enemies:
        if tracker["startupGameMode"] != COMBAT:
            raise SystemExit("--enemies needs a save made during a battle")
        team = start["LayeredBattleCreationParams"]["myEnemyTeam"]["myCharacters"]
        team[:] = [
            {"myCharacterUID": character.upper(), "mySpawnPointUID": place.upper()}
            for character, _, place in (each.partition("@") for each in arguments.enemies)
        ]
        places = [each["mySpawnPointUID"] for each in team]
        if len(set(places)) < len(places):
            raise SystemExit("each enemy needs a place of its own: the game crashed with shared ones")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("source", type=pathlib.Path, help="the folder of saves to start from (it holds 'account')")
    parser.add_argument("target", type=pathlib.Path, help="the new folder; must not exist")
    parser.add_argument("--world", help="the world's identifier, 32 hexadecimal digits")
    parser.add_argument("--connection", help="the identifier of the place in the world where the party appears")
    parser.add_argument("--explore", action="store_true", help="start by walking around instead of in a battle")
    parser.add_argument("--enemies", nargs="+", metavar="CHARACTER@PLACE", help="the battle's enemies and where they appear")
    arguments = parser.parse_args()
    shutil.copytree(arguments.source, arguments.target)
    slots = sorted(arguments.target.rglob(SLOT))
    if not slots:
        raise SystemExit(f"no {SLOT} under {arguments.source}")
    for slot in slots:
        save = read(slot)
        change(save, arguments)
        write(slot, save)
    tracker = flow_of(save)["WorldCrossingTracker"]
    start = tracker["startupWorldData"]
    print("battle" if tracker["startupGameMode"] == COMBAT else "exploration", start["myWorldUID"], start["LevelConnection"])


if __name__ == "__main__":
    main()

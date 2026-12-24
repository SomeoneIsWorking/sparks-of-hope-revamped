# Updates from inside the game

The shared `external/self-update` finds, checks and installs a newer release and brings the old version back when the new one does not
start. The port only gives it the program's facts and shows its state.

| Part | Owner |
|---|---|
| The program's facts, the words for each state, what a press does | `Updates`, `src/updates.*` |
| The cards "Updates" and "Look for updates" under Interface | `port_settings`, `docs/settings-menu.md` |
| Version, public keys, and whether a build may replace itself | `CMakeLists.txt` |

- `begin_updates` is the first thing `main` does; it ends an update that was begun. `confirm_started` follows after 50 pictures: until then the
  new version counts as not started.
- A press to the right on "Updates" does the next step: look, install, close the game and start the new version. The card names the
  state. It has two choices that say the same, and moves between them whenever the state changes, because the game looks its words up
  again only then.
- With a newer version the card shows the first sentence of its release notes, so that one says what is new.
- "Look for updates", Daily unless changed, looks once a day at the start. It installs nothing.
- The new version plays the same game as the one that closed, `docs/game-chooser.md`.
- Under RecompLauncher (`RECOMPLAUNCHER=1`) there is no updater and no card for it.
- Only a build with `SPARKS_RELEASE_BUILD` replaces itself; others say why not.

Trial: `tools/build_appimage.py --test-version 0.0.9 --test-key <key>`, a second one with a higher version, and the shared
`local_release.py serve`; `SPARKS_RELEASE_SERVER` names its address. Packages without these options carry the real keys, which the
tool checks.

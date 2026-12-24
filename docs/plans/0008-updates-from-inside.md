---
id: 0008
title: The port finds and installs its own updates
status: in-progress
created: 2026-12-23
---

Asked for on 2026-12-23 for every port (passed on by the coordinating session): it looks for a newer release and installs it itself.

## Design

- One shared module does it for all ports; it is built elsewhere. This port writes none of its own.
- The settings, Interface, get a row to look for updates, with the running version. It has an identity of its
  own, added to the game's list (`docs/settings-menu.md`).
- Release files keep one name in every version, because the module picks them by it.
- Under RecompLauncher (`RECOMPLAUNCHER=1`) the port neither looks nor installs.

The module is ready (`self-update`, shared), so it goes into the first release, which can then update itself. In the game's look and never
during play: a quiet line when there is a new version, what is new, the update, and whether to look by itself. The key that signs a
release stays on the maintainer's machine and is used through the module's tool.

## Progress

- 2026-12-24: the cards are in the menu and work with a pad: looking, its answer, Off and Daily, Reset (`docs/updates.md`). There is no release yet to
  find.
- 2026-12-24: on the ROG Ally the package 0.0.8 found 0.0.9 on a trial server, installed it, closed the game and started the new version. Left: the
  same from GitHub, once there is a second release.
- 2026-12-24: 0.1.0 found 0.1.1 on GitHub, installed it and started it, saves kept. The card showed the whole release notes; it now shows
  their first sentence. Left: the quiet line outside the settings.

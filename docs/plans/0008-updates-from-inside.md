---
id: 0008
title: The port finds and installs its own updates
status: planned
created: 2026-12-23
---

Asked for on 2026-12-23 for every port (passed on by the coordinating session): it looks for a newer release and installs it itself.

## Design

- One shared module does it for all ports; it is built elsewhere. This port writes none of its own.
- The settings, Interface, get a row to look for updates, with the running version. The game has one identity left for a card
  (`docs/settings-menu.md`), which the choice of the game files takes, so this row needs a new name in the game's list of identities.
- Release files keep one name in every version, because the module picks them by it.
- Under RecompLauncher (`RECOMPLAUNCHER=1`) the port neither looks nor installs.

The first release does not wait for the module.

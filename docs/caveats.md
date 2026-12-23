# Caveats

- 2026-12-23: the port's words in the menu are English in every language of the game. Lifted by words for each of its languages.
- 2026-12-23: Reset in the settings sets back the game's own settings, not the port's. Lifted by a hook on the reset.
- 2026-12-23: a graphics card that reads ASTC itself, such as older Intel ones, gets every 5x5 ASTC texture unpacked, because the sheet of
  buttons is one. It costs memory there. Lifted by choosing for each texture.
- 2026-12-23: a new resolution is used from the next start. The engine makes its pictures once.

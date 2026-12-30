# The game's language

| Part | Owner |
|---|---|
| The languages a player can choose and their numbers | `src/game_language.*` |
| The language at the start, as a console gives it | `closest_language` in switchport's `services/languages.h` |
| Another one while the game runs | `SpokenLanguage`, `src/snowdrop/spoken_language.*` |

- The engine keeps a number each for texts, subtitles and voices, and loads what it needs when one changes (the decomp's `docs/notes/languages.md`).
  `SpokenLanguage` writes them after it found the language as the engine does at its start. What a language lacks stays as it was: a game without
  German voices keeps the ones it has.
- **Sparks of Hope** has no menu for it, so LANGUAGE is among the port's settings and takes effect at once.
- **Kingdom Battle** has LANGUAGE in its title's menu and keeps the choice in its save, over the console's language. The port has no setting of its own there;
  its option only says which language a first start without a save has.

Check in a hidden run: `/language?5` is German, 3 French, 1 English, 0 the computer's; the texts on the screen follow within a second or two.

# The port's words in the game

The game shows a text by a 16-byte identifier that its language files translate. `GameText` (`src/game_text.*`) answers for identifiers
whose first half is `GameText::kPort`, at the place where the game's lookup copies the letters it found (`localization_text_found`).
Every other identifier is left to the game.

The words are English in every language of the game.

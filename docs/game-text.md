# The port's words in the game

The game shows a text by a 16-byte identifier that its language files translate. `GameText` (`src/sparks_of_hope/game_text.*`) answers for identifiers
whose first half is `GameText::kPort`, and for those of the game's texts that it is given, at the place where the game's lookup copies the letters it found (`localization_text_found`).
Every other identifier is left to the game, and so is one whose text is empty at that moment.

A text is made at each lookup, so a card can say something new; the game looks again when the card's choice changes.

The words are English in every language of the game.

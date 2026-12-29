# The interface above 1920x1080

The game's interface is made for 1920x1080 and scales itself to the picture (`external/decomp/docs/notes/interface.md`). Two things in it only work at a
scale of 1. `widen_interface_areas` (`src/sparks_of_hope/interface_areas.*`) puts them right in a larger picture, each time a part has made its widgets and before
they are laid out. Nothing changes at 1080p and below.

- **Areas**: what belongs to a place in the world (speech bubbles, hit signs, damage previews, health bars, markers at the edge) keeps an area of 1920x1080
  around the middle and cuts what is outside of it. Every widget of that size gets the size of the picture, unless it or one above it is scaled.
- **Sizes that follow the content**: the game measures the content in pixels of the picture and scales the result again. Such widgets are marked in a byte the game does not
  use, and the measured size is divided by the picture's scale. Least and largest sizes are multiplied by it, as the game divides them.
  Rows measure without a scale, so what is below one is left alone.

Check at 4K: the ribbon with the game's name in the main menu is above "Continue journey", "Here we go" before a battle is whole, and so is a speech
bubble near the left or right edge.

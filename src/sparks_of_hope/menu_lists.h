#pragma once

#include "game_text.h"

#include <cstddef>
#include <string>
#include <string_view>

namespace sparks::sparks_of_hope {

// The game's readable lists of what its menus hold. A page of them keeps its size, so what the port adds takes the
// space of what the game does not need. See docs/settings-menu.md.

/// A text as the lists write one.
std::string menu_text(const GameText::Identifier &text);

/// Leaves out notes, then the words that the player's language has anyway, until a list has `size` bytes. The words
/// from `end` on are kept, when it is there.
void shorten_texts(std::string &text, std::size_t size, std::string_view end);

} // namespace sparks::sparks_of_hope

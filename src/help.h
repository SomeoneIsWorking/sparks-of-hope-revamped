#pragma once

#include <string_view>

namespace sparks {

/// Prints to the terminal the program was started from. A Windows program with a window is not given one by itself.
void print_help(std::string_view text);

} // namespace sparks

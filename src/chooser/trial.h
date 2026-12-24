#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace sparks::chooser {

/// For tests: the choice without a window. It does the steps and leaves pictures of itself in a folder.
struct ChooserTrial {
  std::filesystem::path folder;
  /// "left", "right", "start", "shot", or how many sixtieths of a second go by.
  std::vector<std::string> steps;
  int width = 1920;
  int height = 1080;
};

} // namespace sparks::chooser

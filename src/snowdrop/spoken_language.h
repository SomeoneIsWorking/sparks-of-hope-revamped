#pragma once

#include <cstdint>
#include <string>

namespace sparks::snowdrop {

/// The language of the engine's texts, subtitles and voices. See docs/language.md.
class SpokenLanguage {
public:
  /// `module` is the place with the address of the pointer to the engine's module for languages.
  explicit SpokenLanguage(std::uint64_t module) : module_(module) {}

  /// The engine loads the texts of the language, named as on the console, and shows them from then on. While the game
  /// runs; one without that language stays as it is.
  void set(const std::string &code) const;

private:
  std::uint64_t module_;
};

} // namespace sparks::snowdrop

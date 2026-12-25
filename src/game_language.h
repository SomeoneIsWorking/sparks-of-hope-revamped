#pragma once

#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace sparks {

/// The game speaks the computer's language.
inline constexpr long kComputerLanguage = 0;

/// A language the player can choose. The options file keeps its number, which never changes.
struct GameLanguage {
  long number;
  /// The console's name for it.
  std::string_view code;
  std::string_view name;
};
/// In the order menus show them. A language one of the games lacks follows the one that game speaks instead.
inline constexpr std::array kGameLanguages{
    GameLanguage{.number = 1, .code = "en-US", .name = "English"},
    GameLanguage{.number = 2, .code = "pt-BR", .name = "Portuguese (Brazil)"},
    GameLanguage{.number = 3, .code = "fr", .name = "French"},
    GameLanguage{.number = 4, .code = "fr-CA", .name = "French (Canada)"},
    GameLanguage{.number = 5, .code = "de", .name = "German"},
    GameLanguage{.number = 6, .code = "it", .name = "Italian"},
    GameLanguage{.number = 7, .code = "es", .name = "Spanish"},
    GameLanguage{.number = 8, .code = "es-419", .name = "Spanish (Latin America)"},
    GameLanguage{.number = 9, .code = "nl", .name = "Dutch"},
    GameLanguage{.number = 10, .code = "ru", .name = "Russian"},
};

/// The console's names of the languages for the player's choice, first choice first.
[[nodiscard]] std::vector<std::string> wanted_languages(long chosen);

} // namespace sparks

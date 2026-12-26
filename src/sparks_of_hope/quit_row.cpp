#include "quit_row.h"

#include "menu_lists.h"
#include "snowdrop/guest_value.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <algorithm>
#include <format>
#include <string>
#include <string_view>

namespace sparks::sparks_of_hope {

using snowdrop::read_guest;

namespace {

/// A page of a list of menus with the pause menu: the game has one, and each add-on its own.
inline constexpr std::size_t kListPageSize = 65536;
inline constexpr std::string_view kMenu = "PauseMenuSettings PauseMenuSettings";
/// The port's row goes before this one, which every list has below the game's ways out.
inline constexpr std::string_view kPhotoMode = "myType PhotoMode\r\n";
inline constexpr std::string_view kItem = "PauseMenuItem ";

/// A kind of row that no list uses, with a question of its own. A kind the scripts do not know gets no question.
inline constexpr std::string_view kKind = "FleeToPlanet";
inline constexpr std::uint32_t kKindPlace = 10;
/// "Are you sure you want to flee the battle?", which the game's row for that asks too.
inline constexpr GameText::Identifier kQuestion{.first = 0x42DF987D62136E77, .second = 0x00014A6628F255A6};

/// Of a node that picks by the kind of the chosen row, and of the value it gives; the question's words are of this
/// kind.
inline constexpr std::uint64_t kOutput = 0x20;
inline constexpr std::uint64_t kValueKind = 0x1E;
inline constexpr std::uint16_t kKindMask = 0xFFF;
inline constexpr std::uint16_t kWords = 5;

/// How long the card waits for the second press.
inline constexpr std::chrono::seconds kAnswerTime{8};

inline constexpr GameText::Identifier kName{.first = GameText::kPort, .second = 0xFF00000001};

} // namespace

DataPages::Rule QuitRow::list_rule() {
  return {.size = kListPageSize, .edit = add_rows};
}

GameText::Texts QuitRow::texts() const {
  return {{kName,
           [] {
             return std::string(QuitEntry::kName);
           }},
          {kQuestion, [this] {
             return own_question_ ? std::string(QuitEntry::kQuestionInGame) : std::string();
           }}};
}

ScriptChoices::Enum QuitRow::choices(std::uint64_t base) {
  return {.type = base + symbols::main::pause_menu_kind_type_methods,
          .stand_ins = {},
          .picked =
              [this](const ScriptChoices::Choice &choice) {
                const auto output = read_guest<std::uint64_t>(choice.pins + kOutput);
                // The other node that picks by the kind draws the rows.
                if ((read_guest<std::uint16_t>(output + kValueKind) & kKindMask) == kWords) {
                  own_question_ = choice.place == kKindPlace;
                }
              },
          .goes_on = [this](const ScriptChoices::Choice &choice) -> ScriptChoices::Next {
            // The menu asks its question before it gets here.
            if (choice.place != kKindPlace) {
              return std::nullopt;
            }
            entry_.quit();
            return 0;
          }};
}

Setting QuitRow::card() {
  return {.section = Setting::Section::Interface,
          .title = std::string(QuitEntry::kName),
          .choices = {{.name =
                           [this] {
                             return std::string(asks() ? "Really quit" : "Quit");
                           },
                       .description =
                           [this] {
                             return std::string(asks() ? "Everything since the last save is lost."
                                                       : "Ends the program.");
                           }}},
          .chosen =
              [] {
                return std::size_t{0};
              },
          .choose = {},
          .reset = {},
          .act =
              [this] {
                press();
              },
          .action =
              [this] {
                return std::string(asks() ? "Yes, quit" : "Quit");
              }};
}

bool QuitRow::asks() const {
  return Clock::now() < asked_until_.load();
}

void QuitRow::press() {
  if (asks()) {
    entry_.quit();
    return;
  }
  asked_until_ = Clock::now() + kAnswerTime;
}

void QuitRow::add_rows(std::span<char> page) {
  const std::size_t menu = std::string_view(page.data(), page.size()).find(kMenu);
  if (menu == std::string_view::npos) {
    return;
  }
  std::string text(page.data(), page.size());
  const std::string row =
      std::format("PauseMenuItem QuitGame\r\n{{\r\nmyName {0}\r\nmyType {1}\r\n}}\r\n", menu_text(kName), kKind);
  std::size_t rows = 0;
  for (std::size_t at = text.find(kPhotoMode, menu); at != std::string::npos; at = text.find(kPhotoMode, at)) {
    text.insert(text.rfind(kItem, at), row);
    at += row.size() + kPhotoMode.size();
    ++rows;
  }
  if (rows == 0) {
    return;
  }
  shorten_texts(text, page.size(), {});
  if (text.size() > page.size()) {
    lucent::warn("quit", "no room for the port's row in the game's pause menu");
    return;
  }
  // The next page goes on in the middle of a line.
  text.insert(text.rfind(row), page.size() - text.size(), '\n');
  std::ranges::copy(text, page.begin());
  lucent::info("quit", "the port's row is in {} lists of the game's pause menu", rows);
}

} // namespace sparks::sparks_of_hope

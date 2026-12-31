#include "game_language.h"
#include "port_settings.h"
#include "quit_entry.h"
#include "sparks_of_hope/quit_row.h"
#include "sparks_of_hope/settings_menu.h"

#include <cstdio>
#include <cstring>
#include <exception>
#include <filesystem>
#include <span>
#include <string>
#include <string_view>
#include <vector>

// Does every setting of the port reach the settings screen of Sparks of Hope, whatever a player's copy shows? The pages
// here have the sizes and the marks of the game's own lists, and nothing else of them.

namespace {

using sparks::sparks_of_hope::DataPages;

struct Shape {
  std::size_t size;
  std::size_t place;
};

std::string page(Shape shape, std::string_view words) {
  std::string text(shape.size, '\n');
  std::memcpy(text.data() + shape.place, words.data(), words.size());
  return text;
}

/// A page of a list, with a note of the game's makers whose space the port may take.
std::string list_page(Shape shape, std::string_view section) {
  std::string text =
      page(shape, std::string(section) + "\r\nmySettingComponents\r\n{\r\n}\r\nLanguageSyntaxRelatedSettings");
  const std::string note = R"(contextComment = \")" + std::string(10000, 'n') + R"(\", )";
  return text.replace(0, note.size(), note);
}

std::string word_after(std::string_view text, std::string_view mark, std::size_t &at) {
  at = text.find(mark, at);
  if (at == std::string_view::npos) {
    return {};
  }
  at += mark.size();
  return std::string(text.substr(at, text.find("\r\n", at) - at));
}

/// Whether as many cards as there are settings came out, each with a name the game's list of names has.
bool all_shown(std::vector<sparks::Setting> settings) {
  const std::size_t wanted = settings.size();
  const sparks::sparks_of_hope::SettingsMenu menu(std::move(settings));
  std::string names =
      page({.size = 3202, .place = 100},
           "\r\nColorBlind\r\nBoatSteering\r\nVehicle\r\nSpeakerSetup\r\nMenuLanguage\r\nSubtitleBackground\r\n");
  // The help the port may take the space of.
  for (std::size_t at = 300; at + 80 < names.size(); at += 80) {
    const std::string help = " tooltip=\"" + std::string(60, 'h') + "\"";
    names.replace(at, help.size(), help);
  }
  std::vector<std::string> pages{
      names,
      list_page({.size = 65536, .place = 57648}, "mySettingMenuCategory Controller"),
      list_page({.size = 19720, .place = 12385}, "mySettingMenuCategory Interface"),
  };
  for (std::string &text : pages) {
    for (const DataPages::Rule &rule : menu.list_rules()) {
      if (rule.size == text.size()) {
        rule.edit(text);
      }
    }
  }
  std::size_t cards = 0;
  for (const std::string &text : std::span(pages).subspan(1)) {
    for (std::size_t at = 0;;) {
      const std::string name = word_after(text, "myIdentity ", at);
      if (name.empty()) {
        break;
      }
      ++cards;
      if (pages[0].find("\n" + name + "\r\n") == std::string::npos) {
        std::printf("the game does not know the card %s\n", name.c_str());
        return false;
      }
    }
  }
  std::printf("%zu of %zu settings\n", cards, wanted);
  return cards == wanted;
}

} // namespace

int main(int count, char **arguments) {
  if (count != 2) {
    std::puts("settings_menu_test FOLDER: checks that all settings reach the settings screen; FOLDER is for its file "
              "of options");
    return 2;
  }
  try {
    const std::filesystem::path folder = arguments[1];
    sparks::PlayerOptions options(folder / "settings_menu_test.cfg");
    sparks::Updates updates(folder, {});
    sparks::FilesRequest files;
    sparks::QuitEntry quit;
    sparks::sparks_of_hope::QuitRow row(quit);
    std::vector<std::string> languages;
    languages.reserve(sparks::kGameLanguages.size());
    for (const sparks::GameLanguage &language : sparks::kGameLanguages) {
      languages.emplace_back(language.code);
    }
    bool holds = true;
    // Under a launcher there are no updates, and the files are the launcher's.
    for (const bool launcher : {false, true}) {
      std::vector<sparks::Setting> settings =
          sparks::port_settings(options, languages, launcher ? nullptr : &updates, launcher ? nullptr : &files);
      settings.push_back(row.card());
      holds = all_shown(std::move(settings)) && holds;
    }
    return holds ? 0 : 1;
  } catch (const std::exception &error) {
    std::printf("the game would not start: %s\n", error.what());
    return 1;
  }
}

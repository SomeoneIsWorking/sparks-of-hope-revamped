#include "settings_menu.h"

#include "menu_lists.h"
#include "snowdrop/guest_value.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <algorithm>
#include <array>
#include <cstring>
#include <format>
#include <functional>
#include <string_view>
#include <utility>

namespace sparks::sparks_of_hope {

using snowdrop::read_guest;

namespace {

/// A page of the game's list of settings, and where the name of a section stands in it.
struct ListPage {
  std::size_t size;
  std::size_t place;
  std::string_view category;
};
inline constexpr std::array kPages{
    ListPage{.size = 65536, .place = 57648, .category = "mySettingMenuCategory Controller"},
    ListPage{.size = 19720, .place = 12385, .category = "mySettingMenuCategory Interface"},
};
inline constexpr std::string_view kEntries = "mySettingComponents";
/// The name of a text in a list, which nothing else mentions.
inline constexpr std::string_view kListText = "\r\nvarmap ";
inline constexpr std::string_view kListTextEnd = " \"contextComment";
/// Hints for the game's translators.
inline constexpr std::string_view kMostLetters = "maxLength = ";
inline constexpr std::string_view kSection = "sectionId = ";
/// The name of a card.
inline constexpr std::string_view kCard = "SettingComponent ";
inline constexpr std::string_view kCardEnd = " < uid=";
/// "Online" of the game's icons of the settings, a rocket.
inline constexpr std::string_view kButtonIcon =
    R"(myIcon "mySpriteId = 886565089, mySpritesheet = F\"moria/ui/spritesheets/ui_menu_settings_icons_ss.spritesheet\"")";
inline constexpr std::string_view kAfterSettings = "LanguageSyntaxRelatedSettings";

/// The file that lists the identities, and the last name in it.
inline constexpr std::size_t kIdentityFileSize = 3202;
inline constexpr std::string_view kLastIdentity = "SubtitleBackground\r\n";
/// Help for the game's makers, which takes the space of the new names.
inline constexpr std::string_view kHelp = " tooltip=\"";
/// Where the names the port adds begin; the scripts know those before it.
inline constexpr std::uint32_t kFirstAdded = 32;

/// The game's name for a card, and its place in the game's list of them.
struct Identity {
  std::string name;
  std::uint32_t place;
};
/// Those the game has without an entry.
struct FreeIdentity {
  std::string_view name;
  std::uint32_t place;
};
inline constexpr std::array kFreeIdentities{
    FreeIdentity{.name = "ColorBlind", .place = 26},
    FreeIdentity{.name = "SubtitleBackground", .place = 31},
    FreeIdentity{.name = "BoatSteering", .place = 30},
    FreeIdentity{.name = "Vehicle", .place = 12},
    FreeIdentity{.name = "SpeakerSetup", .place = 24},
    FreeIdentity{.name = "MenuLanguage", .place = 25},
};

/// An entry has one of the game's free identities, or after those one the port adds.
Identity identity_of(std::size_t entry) {
  if (entry < kFreeIdentities.size()) {
    const FreeIdentity &free = kFreeIdentities.at(entry);
    return {.name = std::string(free.name), .place = free.place};
  }
  const auto added = static_cast<std::uint32_t>(entry - kFreeIdentities.size());
  return {.name = std::format("P{}", added + 1), .place = kFirstAdded + added};
}

/// A card with more choices than this has two faces, which both say the current choice, and no bar of positions, to
/// save space. The game reads a card's words again only when its face changes.
inline constexpr std::size_t kMostFaces = 4;

/// The game's own button. The port's takes what the scripts have for it.
inline constexpr std::uint32_t kGameButton = 28;
/// The words of its prompt, "Nintendo eShop".
inline constexpr GameText::Identifier kGamePrompt{.first = 0x42DF987D6253ED28, .second = 0x0004D3E4DD548136};
/// The identity whose input the port's others take in a node that picks by it.
inline constexpr std::uint32_t kStandIn = 26;
/// More identities than there can be.
inline constexpr std::uint32_t kNoPlace = 0xFFF;

/// The parts of an entry's words, in the second half of their identifiers.
inline constexpr std::uint64_t kTitle = 1;
inline constexpr std::uint64_t kDescriptions = 0x10;
inline constexpr std::uint64_t kNames = 0x20;

/// The output of the experience setting, which the node for a press to either side has wired. It leads to a check of
/// the value: the one for a press to the left also has the output of a failed check wired.
inline constexpr std::size_t kExperienceOutput = 4;
inline constexpr std::size_t kCheckPassed = 2;
inline constexpr std::size_t kCheckFailed = 3;
/// How many pins the node has that plays the sound of a changed setting; there is one for each side.
inline constexpr std::size_t kSoundPins = 26;
/// The outputs of the sections that can be set back, which only the node for a confirmed reset has wired.
inline constexpr std::array<std::size_t, 6> kResetOutputs{3, 4, 5, 6, 8, 9};
inline constexpr std::size_t kUnusedResetOutput = 7;
inline constexpr std::size_t kMostResetOutputs = 16;
inline constexpr std::array kResets{
    std::pair<std::size_t, Setting::Section>{4, Setting::Section::Controls},
    std::pair<std::size_t, Setting::Section>{8, Setting::Section::Interface},
};

inline constexpr std::uint64_t kPins = 0x20;
inline constexpr std::uint64_t kDataKind = 0x1E;
inline constexpr std::uint16_t kKindMask = 0xFFF;
inline constexpr std::uint16_t kInteger = 2;
inline constexpr std::uint64_t kDataFlags = 0x1F;
inline constexpr std::uint8_t kElsewhere = 0x10;

/// The data a pin points to, which may itself only name another place.
std::uint64_t data_of(std::uint64_t pin) {
  return (read_guest<std::uint8_t>(pin + kDataFlags) & kElsewhere) != 0 ? read_guest<std::uint64_t>(pin) : pin;
}

GameText::Identifier text_of(std::size_t entry, std::uint64_t part) {
  return {.first = GameText::kPort, .second = static_cast<std::uint64_t>(entry + 1) << 32U | part};
}

/// Adds the port's identities for that many entries to the file that lists them.
void add_identities(std::span<char> page, std::size_t entries) {
  std::string text(page.data(), page.size());
  const std::size_t last = text.find(kLastIdentity);
  if (last == std::string::npos) {
    return;
  }
  std::string added;
  for (std::size_t entry = kFreeIdentities.size(); entry < entries; ++entry) {
    added += std::format("{}\r\n", identity_of(entry).name);
  }
  text.insert(last + kLastIdentity.size(), added);
  while (text.size() > page.size()) {
    const std::size_t help = text.find(kHelp);
    if (help == std::string::npos) {
      lucent::warn("settings", "no room for the port's names in the game's list of settings");
      return;
    }
    text.erase(help, text.find('"', help + kHelp.size()) + 1 - help);
  }
  text.resize(page.size(), '\n');
  std::ranges::copy(text, page.begin());
}

/// Gives a number of one digit to every field of that name in the settings.
void shorten_numbers(std::string &text, std::string_view field, char digit) {
  for (std::size_t at = text.find(field); at < text.find(kAfterSettings); at = text.find(field, at)) {
    at += field.size();
    text.replace(at, text.find_first_not_of("-0123456789", at) - at, 1, digit);
  }
}

/// Gives the cards short names. Nothing else mentions the game's.
void number_cards(std::string &text) {
  std::size_t number = 0;
  for (std::size_t at = text.find(kCard); at != std::string::npos; at = text.find(kCard, at)) {
    at += kCard.size();
    text.replace(at, text.find(kCardEnd, at) - at, std::format("P{}", number++));
  }
}

/// Gives the texts of the lists numbers for names.
void number_texts(std::string &text) {
  std::size_t number = 0;
  for (std::size_t at = text.find(kListText); at != std::string::npos; at = text.find(kListText, at)) {
    at += kListText.size();
    text.replace(at, text.find(kListTextEnd, at) - at, std::format("t{}", number++));
  }
}

/// Leaves out the spaces around the equals signs of the fields.
void close_up(std::string &text) {
  constexpr std::string_view kSpaced = " = ";
  std::string closed;
  closed.reserve(text.size());
  for (std::size_t from = 0; from < text.size();) {
    const std::size_t at = std::min(text.find(kSpaced, from), text.size());
    closed.append(text, from, at - from);
    if (at < text.size()) {
      closed += '=';
    }
    from = at + kSpaced.size();
  }
  text = std::move(closed);
}

/// Makes a text fit a page by leaving out what the game does not need of it.
bool shorten(std::string &text, std::size_t size) {
  shorten_texts(text, size, kAfterSettings);
  if (text.size() > size) {
    // The carriage returns have to stay: without them the game drops the whole list.
    std::erase(text, '\t');
  }
  if (text.size() > size) {
    number_texts(text);
  }
  if (text.size() > size) {
    shorten_numbers(text, kMostLetters, '9');
    shorten_numbers(text, kSection, '0');
  }
  if (text.size() > size) {
    number_cards(text);
  }
  if (text.size() > size) {
    close_up(text);
  }
  return text.size() <= size;
}

bool is_folded(const Setting &entry) {
  return entry.choices.size() > kMostFaces;
}

/// How many positions the bar of a card has. One with more choices than faces has none.
std::size_t positions_of(const Setting &entry) {
  return is_folded(entry) ? 0 : entry.choices.size();
}

std::size_t faces_of(const Setting &entry) {
  return is_folded(entry) ? 2 : entry.choices.size();
}

/// The words of one choice, or of the current one on a folded card.
std::function<std::string()>
words(const Setting &entry, std::size_t face, std::function<std::string()> Setting::Choice::*part) {
  if (!is_folded(entry)) {
    return entry.choices.at(face).*part;
  }
  return [&entry, part] {
    return (entry.choices.at(entry.chosen()).*part)();
  };
}

/// What a button says: its state, then what that means.
std::string button_words(const Setting &entry) {
  const Setting::Choice &state = entry.choices.at(entry.chosen());
  return std::format("{}: {}", state.name(), state.description());
}

/// A press to the right or the left of a card; whether it did anything.
bool press_entry(const Setting &entry, bool more) {
  if (entry.act) {
    return false;
  }
  const std::size_t chosen = entry.chosen();
  if (more ? chosen + 1 >= entry.choices.size() : chosen == 0) {
    return false;
  }
  entry.choose(more ? chosen + 1 : chosen - 1);
  return true;
}

} // namespace

SettingsMenu::SettingsMenu(std::vector<Setting> entries) : entries_(std::move(entries)) {}

std::vector<ScriptChoices::Enum> SettingsMenu::choices(std::uint64_t base) {
  // The port's identities take what the scripts have for others: its button for the game's, the rest for one kind of
  // card.
  std::vector<ScriptChoices::StandIn> stand_ins{{.first = kFirstAdded, .last = kNoPlace, .as = kStandIn}};
  for (std::size_t entry = 0; entry < entries_.size(); ++entry) {
    if (entries_[entry].act) {
      const std::uint32_t place = identity_of(entry).place;
      stand_ins.push_back({.first = place, .last = place, .as = kGameButton});
    }
  }
  return {{.type = base + symbols::main::setting_identity_type_methods,
           .stand_ins = std::move(stand_ins),
           .picked =
               [this](const ScriptChoices::Choice &choice) {
                 show_value(choice);
               },
           .goes_on =
               [this](const ScriptChoices::Choice &choice) {
                 return press(choice);
               }},
          {.type = 0, .stand_ins = {}, .picked = {}, .goes_on = [this](const ScriptChoices::Choice &choice) {
             reset(choice);
             return ScriptChoices::Next();
           }}};
}

std::vector<DataPages::Rule> SettingsMenu::list_rules() const {
  std::vector<DataPages::Rule> rules{{.size = kIdentityFileSize, .edit = [this](std::span<char> page) {
                                        add_identities(page, entries_.size());
                                      }}};
  for (const Setting::Section section : {Setting::Section::Controls, Setting::Section::Interface}) {
    rules.push_back(
        {.size = kPages.at(static_cast<std::size_t>(section)).size, .edit = [this, section](std::span<char> page) {
           add_entries(page, section);
         }});
  }
  return rules;
}

GameText::Texts SettingsMenu::texts() const {
  GameText::Texts texts;
  texts.emplace(kGamePrompt, [this] {
    return prompt();
  });
  for (std::size_t entry = 0; entry < entries_.size(); ++entry) {
    texts.emplace(text_of(entry, kTitle), [title = entries_[entry].title] {
      return title;
    });
    if (entries_[entry].act) {
      texts.emplace(text_of(entry, kDescriptions), [&button = entries_[entry]] {
        return button_words(button);
      });
      continue;
    }
    for (std::size_t face = 0; face < faces_of(entries_[entry]); ++face) {
      texts.emplace(text_of(entry, kDescriptions + face), words(entries_[entry], face, &Setting::Choice::description));
      texts.emplace(text_of(entry, kNames + face), words(entries_[entry], face, &Setting::Choice::name));
    }
  }
  return texts;
}

std::string SettingsMenu::written(Setting::Section section) const {
  std::string added;
  for (std::size_t entry = 0; entry < entries_.size(); ++entry) {
    if (entries_[entry].section != section) {
      continue;
    }
    if (entries_[entry].act) {
      added += std::format("InputBoxSettingComponent P{0} < uid=5350524B0000000200000000{0:08X} >\r\n{{\r\n"
                           "myIdentity {1}\r\nmyTitle {2}\r\nmyDescription {3}\r\n{4}\r\nmyIsOnlyIcon TRUE\r\n}}\r\n",
                           entry + 1,
                           identity_of(entry).name,
                           menu_text(text_of(entry, kTitle)),
                           menu_text(text_of(entry, kDescriptions)),
                           kButtonIcon);
      continue;
    }
    const std::size_t faces = faces_of(entries_[entry]);
    added += std::format("SelectorSettingComponent P{0} < uid=5350524B0000000200000000{0:08X} >\r\n{{\r\n"
                         "myIdentity {1}\r\nmyTitle {2}\r\nmyGaugeNumber {3}\r\n",
                         entry + 1,
                         identity_of(entry).name,
                         menu_text(text_of(entry, kTitle)),
                         positions_of(entries_[entry]));
    for (const auto &[name, part] :
         {std::pair("myGaugeDescriptions", kDescriptions), std::pair("myActiveTexts", kNames)}) {
      added += std::format("{}\r\n{{\r\n", name);
      for (std::size_t face = 0; face < faces; ++face) {
        added += std::format("varmap C{} {}\r\n", face, menu_text(text_of(entry, part + face)));
      }
      added += "}\r\n";
    }
    added += "}\r\n";
  }
  return added;
}

void SettingsMenu::add_entries(std::span<char> page, Setting::Section section) const {
  const ListPage &known = kPages.at(static_cast<std::size_t>(section));
  const std::string_view whole(page.data(), page.size());
  if (whole.substr(known.place, known.category.size()) != known.category) {
    return;
  }
  std::string text(whole);
  text.insert(text.find('{', text.find(kEntries, known.place)) + 1, "\r\n" + written(section));
  if (!shorten(text, page.size())) {
    lucent::warn("settings", "the port's settings need {} bytes more in the game's list", text.size() - page.size());
    return;
  }
  lucent::info("settings", "the port's settings are in the game's list, {} bytes left", page.size() - text.size());
  text.resize(page.size(), '\n');
  std::ranges::copy(text, page.begin());
}

const Setting *SettingsMenu::entry_at(std::uint32_t place) const {
  for (std::size_t entry = 0; entry < entries_.size(); ++entry) {
    if (identity_of(entry).place == place) {
      return &entries_[entry];
    }
  }
  return nullptr;
}

std::string SettingsMenu::prompt() const {
  const Setting *button = button_;
  std::string words = button == nullptr ? std::string() : button->action();
  // As the game writes its own.
  std::ranges::transform(words, words.begin(), [](char letter) {
    return letter >= 'a' && letter <= 'z' ? static_cast<char>(letter - 'a' + 'A') : letter;
  });
  return words;
}

void SettingsMenu::show_value(const ScriptChoices::Choice &choice) {
  const Setting *entry = entry_at(choice.place);
  if (choice.place == kGameButton || (entry != nullptr && entry->act)) {
    button_ = entry;
  }
  const std::uint64_t output = read_guest<std::uint64_t>(choice.pins + kPins);
  if (entry == nullptr || (read_guest<std::uint16_t>(output + kDataKind) & kKindMask) != kInteger) {
    return;
  }
  const auto chosen = static_cast<std::int32_t>(entry->chosen() % faces_of(*entry));
  std::memcpy(reinterpret_cast<void *>(data_of(output)), &chosen, sizeof(chosen)); // NOLINT(performance-no-int-to-ptr)
}

ScriptChoices::Next SettingsMenu::press(const ScriptChoices::Choice &choice) {
  const Setting *entry = entry_at(choice.place);
  if (entry == nullptr) {
    return std::nullopt;
  }
  if (entry->act && !ScriptNodes::wires_of(choice.pins, kGameButton + ScriptChoices::kFirstOutput).empty()) {
    entry->act();
    return 0;
  }
  const auto experience = ScriptNodes::wires_of(choice.pins, kExperienceOutput);
  if (experience.empty()) {
    return std::nullopt;
  }
  const ScriptNodes nodes(choice.pins, kExperienceOutput);
  const auto check = nodes.outputs(experience.front().node);
  if (check.size() <= kCheckPassed || check[kCheckPassed].empty()) {
    lucent::warn("settings", "the game's script does not say which side was pressed");
    return std::nullopt;
  }
  const bool more = check.size() <= kCheckFailed || check[kCheckFailed].empty();
  const auto sound = nodes.find(experience, kSoundPins);
  if (!press_entry(*entry, more) || !sound) {
    return 0;
  }
  changed_.first = *sound;
  return reinterpret_cast<std::uint64_t>(&changed_);
}

void SettingsMenu::reset(const ScriptChoices::Choice &choice) const {
  if (choice.place >= choice.places) {
    return;
  }
  const std::size_t output = choice.place + ScriptChoices::kFirstOutput;
  const std::size_t outputs = choice.places + ScriptChoices::kFirstOutput;
  const auto wired = [&](std::size_t other) {
    return other < outputs && !ScriptNodes::wires_of(choice.pins, other).empty();
  };
  const auto known = std::ranges::find(kResets, output, &std::pair<std::size_t, Setting::Section>::first);
  if (known == kResets.end() || outputs > kMostResetOutputs || !std::ranges::all_of(kResetOutputs, wired) ||
      wired(kUnusedResetOutput)) {
    return;
  }
  for (const Setting &entry : entries_) {
    if (entry.section == known->second && entry.reset) {
      entry.reset();
    }
  }
}

} // namespace sparks::sparks_of_hope

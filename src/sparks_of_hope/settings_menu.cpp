#include "settings_menu.h"

#include "build.h"
#include "snowdrop/guest_value.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <algorithm>
#include <array>
#include <cstring>
#include <format>
#include <functional>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;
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
/// Notes for the game's makers, which take the space of the new entries.
inline constexpr std::string_view kNote = "contextComment = \\\"";
inline constexpr std::string_view kNoteEnd = "\\\", ";
inline constexpr std::string_view kWords = "text = \\\"";
inline constexpr std::string_view kWordsEnd = "\\\"\"";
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

/// Identities without an entry of the game, with their places in its list.
struct Identity {
  std::string_view name;
  std::uint32_t place;
};
inline constexpr std::array kIdentities{
    Identity{.name = "ColorBlind", .place = 26},
    Identity{.name = "SubtitleBackground", .place = 31},
    Identity{.name = "BoatSteering", .place = 30},
    Identity{.name = "Vehicle", .place = 12},
    Identity{.name = "SpeakerSetup", .place = 24},
    Identity{.name = "MenuLanguage", .place = 25},
    Identity{.name = "P1", .place = kFirstAdded},
    Identity{.name = "P2", .place = kFirstAdded + 1},
    Identity{.name = "P3", .place = kFirstAdded + 2},
};

/// A card with more choices than this has two faces, which both say the current choice, and no bar of positions, to
/// save space. The game reads a card's words again only when its face changes.
inline constexpr std::size_t kMostFaces = 4;

/// The game's own button. The port's takes what the scripts have for it.
inline constexpr std::uint32_t kGameButton = 28;
/// The words of its prompt, "Nintendo eShop".
inline constexpr GameText::Identifier kGamePrompt{.first = 0x42DF987D6253ED28, .second = 0x0004D3E4DD548136};
/// The input of the first identity in a node that selects by it, and the identity whose input the port's others take.
inline constexpr std::uint32_t kFirstInput = 2;
inline constexpr std::uint32_t kStandIn = 26;
/// More identities than there can be.
inline constexpr std::uint32_t kNoPlace = 0xFFF;

/// The parts of an entry's words, in the second half of their identifiers.
inline constexpr std::uint64_t kTitle = 1;
inline constexpr std::uint64_t kDescriptions = 0x10;
inline constexpr std::uint64_t kNames = 0x20;

/// Which output of a node belongs to the first identity.
inline constexpr std::uint32_t kFirstOutput = 3;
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
inline constexpr std::uint64_t kNodeType = 0x28;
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

std::string text_line(std::size_t entry, std::uint64_t part) {
  const GameText::Identifier text = text_of(entry, part);
  return std::format(
      R"("contextComment = \"\", enabled = true, guid = #{:016X}{:016X}, lineVersion = 0, maxLength = 9, )"
      R"(sectionId = 0, text = \"\"")",
      text.first,
      text.second);
}

/// Adds the port's identities to the file that lists them.
void add_identities(std::span<char> page) {
  std::string text(page.data(), page.size());
  const std::size_t last = text.find(kLastIdentity);
  if (last == std::string::npos) {
    return;
  }
  std::string added;
  for (const Identity &identity : kIdentities) {
    if (identity.place >= kFirstAdded) {
      added += std::format("{}\r\n", identity.name);
    }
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

/// Empties what stands between `before` and `after` from the start of a text to its place `end`, until the text fits.
void leave_out(
    std::string &text, std::size_t size, std::string_view before, std::string_view after, std::string_view end) {
  for (std::size_t at = 0; text.size() > size;) {
    at = text.find(before, at);
    if (at >= (end.empty() ? std::string::npos : text.find(end))) {
      return;
    }
    at += before.size();
    text.erase(at, text.find(after, at) - at);
  }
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
  leave_out(text, size, kNote, kNoteEnd, {});
  // The words of the game's own cards, which the player's language has anyway.
  leave_out(text, size, kWords, kWordsEnd, kAfterSettings);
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

/// The place of the first button among the identities.
std::uint32_t place_of_button(std::span<const Setting> entries) {
  const auto button = std::ranges::find_if(entries, [](const Setting &entry) {
    return bool{entry.act};
  });
  return button == entries.end() ? kNoPlace : kIdentities.at(static_cast<std::size_t>(button - entries.begin())).place;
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

SettingsMenu::SettingsMenu(switchport::Game &game, std::vector<Setting> entries) : entries_(std::move(entries)) {
  if (entries_.size() > kIdentities.size()) {
    throw std::invalid_argument("the game's settings screen has no room for so many entries");
  }
  const std::uint64_t base = known_program(game, kBuild).base;
  identities_ = base + symbols::main::setting_identity_type_methods;
  switchport::kernel::Process &process = game.process();

  const std::uint64_t pick = base + symbols::main::script_enum_select_pick;
  const std::uint64_t copy = base + symbols::main::script_copy_value;
  const std::uint64_t picked = base + symbols::main::script_enum_select_return;
  const std::uint64_t code = process.add_page();
  const std::uint64_t value = process.expose("setting shown", [this](switchport::cpu::Core &core) {
    pick_value(core);
  });
  process.write_code(code,
                     std::array{
                         0xB9000BE0U, // str w0, [sp, #8]
                         0xF9401689U, // ldr x9, [x20, #0x28]
                         0xF9400129U, // ldr x9, [x9]
                         arm64::page_of(10, {code, identities_}),
                         arm64::add_offset_of(10, identities_),
                         0xEB0A013FU,                                     // cmp x9, x10
                         0x54000281U,                                     // b.ne other
                         0x7100801FU,                                     // cmp w0, #kFirstAdded
                         0x52800009U | (kStandIn + kFirstInput) << 5U,    // mov w9, #...
                         0x1A882128U,                                     // csel w8, w9, w8, hs
                         0x7100001FU | place_of_button(entries_) << 10U,  // cmp w0, #...
                         0x52800009U | (kGameButton + kFirstInput) << 5U, // mov w9, #...
                         0x1A880128U,                                     // csel w8, w9, w8, eq
                         0x8B284E68U,                                     // add x8, x19, w8, uxtw #3
                         0xF9401101U,                                     // ldr x1, [x8, #0x20]
                         0xB4000101U,                                     // cbz x1, back
                         0xF9401260U,                                     // ldr x0, [x19, #0x20]
                         arm64::page_of(17, {code, copy}),
                         arm64::add_offset_of(17, copy),
                         0xD63F0220U, // blr x17
                         arm64::page_of(17, {code, value}),
                         arm64::add_offset_of(17, value),
                         0xD63F0220U,                        // blr x17
                         arm64::page_of(16, {code, picked}), // back:
                         arm64::add_offset_of(16, picked),
                         arm64::jump(16),
                         0x8B284E68U, // other: add x8, x19, w8, uxtw #3
                         0xF9401101U, // ldr x1, [x8, #0x20]
                         0xB4FFFF61U, // cbz x1, back
                         0xF9401260U, // ldr x0, [x19, #0x20]
                         arm64::page_of(17, {code, copy}),
                         arm64::add_offset_of(17, copy),
                         0xD63F0220U, // blr x17
                         0x17FFFFF6U, // b back
                     });
  process.write_code(pick, std::array{arm64::page_of(16, {pick, code}), arm64::jump(16)});

  const std::uint64_t choice = base + symbols::main::script_enum_impulse_choice;
  const std::uint64_t next = choice + 2 * sizeof(std::uint32_t);
  const std::uint64_t follow = base + symbols::main::script_enum_impulse_wires + 2 * sizeof(std::uint32_t);
  const std::uint64_t press_code = process.add_page();
  const std::uint64_t pressed = process.expose("setting pressed", [this](switchport::cpu::Core &core) {
    press(core);
  });
  process.write_code(press_code,
                     std::array{
                         arm64::page_of(17, {press_code, pressed}),
                         arm64::add_offset_of(17, pressed),
                         0xD63F0220U, // blr x17
                         0xB50000C9U, // cbnz x9, chosen
                         0x11000C08U, // add w8, w0, #3
                         0x6B15001FU, // cmp w0, w21
                         arm64::page_of(16, {press_code, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                         arm64::page_of(16, {press_code, follow}), // chosen:
                         arm64::add_offset_of(16, follow),
                         arm64::jump(16),
                     });
  process.write_code(choice, std::array{arm64::page_of(16, {choice, press_code}), arm64::jump(16)});
}

std::vector<DataPages::Rule> SettingsMenu::list_rules() const {
  std::vector<DataPages::Rule> rules{{.size = kIdentityFileSize, .edit = add_identities}};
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
                           kIdentities.at(entry).name,
                           text_line(entry, kTitle),
                           text_line(entry, kDescriptions),
                           kButtonIcon);
      continue;
    }
    const std::size_t faces = faces_of(entries_[entry]);
    added += std::format("SelectorSettingComponent P{0} < uid=5350524B0000000200000000{0:08X} >\r\n{{\r\n"
                         "myIdentity {1}\r\nmyTitle {2}\r\nmyGaugeNumber {3}\r\n",
                         entry + 1,
                         kIdentities.at(entry).name,
                         text_line(entry, kTitle),
                         positions_of(entries_[entry]));
    for (const auto &[name, part] :
         {std::pair("myGaugeDescriptions", kDescriptions), std::pair("myActiveTexts", kNames)}) {
      added += std::format("{}\r\n{{\r\n", name);
      for (std::size_t face = 0; face < faces; ++face) {
        added += std::format("varmap C{} {}\r\n", face, text_line(entry, part + face));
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
  const auto known = std::span(kIdentities).first(entries_.size());
  const auto found = std::ranges::find(known, place, &Identity::place);
  return found == known.end() ? nullptr : &entries_[static_cast<std::size_t>(found - known.begin())];
}

std::string SettingsMenu::prompt() const {
  const Setting *button = button_;
  return button == nullptr ? std::string() : button->action();
}

void SettingsMenu::pick_value(const switchport::cpu::Core &core) {
  const auto place = read_guest<std::uint32_t>(core.sp() + 8);
  const Setting *entry = entry_at(place);
  if (place == kGameButton || (entry != nullptr && entry->act)) {
    button_ = entry;
  }
  const std::uint64_t output = read_guest<std::uint64_t>(core.x(19) + kPins);
  if (entry == nullptr || (read_guest<std::uint16_t>(output + kDataKind) & kKindMask) != kInteger) {
    return;
  }
  const auto chosen = static_cast<std::int32_t>(entry->chosen() % faces_of(*entry));
  std::memcpy(reinterpret_cast<void *>(data_of(output)), &chosen, sizeof(chosen)); // NOLINT(performance-no-int-to-ptr)
}

void SettingsMenu::press(switchport::cpu::Core &core) {
  const std::uint64_t pins = core.x(19);
  const auto place = static_cast<std::uint32_t>(core.x(0));
  const auto places = static_cast<std::uint32_t>(core.x(21));
  core.set_x(9, 0);
  if (place < places) {
    reset(pins, {.pin = place + kFirstOutput, .pins = places + kFirstOutput});
  }
  const Setting *entry = entry_at(place);
  if (entry == nullptr || read_guest<std::uint64_t>(read_guest<std::uint64_t>(core.x(20) + kNodeType)) != identities_) {
    return;
  }
  if (entry->act && !ScriptNodes::wires_of(pins, kGameButton + kFirstOutput).empty()) {
    entry->act();
    core.set_x(9, 1);
    core.set_x(20, 0);
    return;
  }
  const auto experience = ScriptNodes::wires_of(pins, kExperienceOutput);
  if (experience.empty()) {
    return;
  }
  const ScriptNodes nodes(pins, kExperienceOutput);
  const auto check = nodes.outputs(experience.front().node);
  if (check.size() <= kCheckPassed || check[kCheckPassed].empty()) {
    lucent::warn("settings", "the game's script does not say which side was pressed");
    return;
  }
  const bool more = check.size() <= kCheckFailed || check[kCheckFailed].empty();
  core.set_x(9, 1);
  core.set_x(20, 0);
  if (!press_entry(*entry, more)) {
    return;
  }
  if (const auto sound = nodes.find(experience, kSoundPins)) {
    changed_.first = *sound;
    core.set_x(20, reinterpret_cast<std::uint64_t>(&changed_));
  }
}

void SettingsMenu::reset(std::uint64_t pins, const Chosen &output) const {
  const auto wired = [&](std::size_t other) {
    return other < output.pins && !ScriptNodes::wires_of(pins, other).empty();
  };
  const auto known = std::ranges::find(kResets, output.pin, &std::pair<std::size_t, Setting::Section>::first);
  if (known == kResets.end() || output.pins > kMostResetOutputs || !std::ranges::all_of(kResetOutputs, wired) ||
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

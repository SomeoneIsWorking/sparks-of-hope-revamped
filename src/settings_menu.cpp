#include "settings_menu.h"

#include "known_build.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <algorithm>
#include <array>
#include <cstring>
#include <format>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace sparks {

namespace arm64 = switchport::cpu::arm64;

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
/// Notes for the game's makers, which take the space of the new entries. The rules of the language after the settings
/// stay whole.
inline constexpr std::string_view kNote = "contextComment = \\\"";
inline constexpr std::string_view kNoteEnd = "\\\", ";
inline constexpr std::string_view kWords = "text = \\\"";
inline constexpr std::string_view kWordsEnd = "\\\"\"";
inline constexpr std::string_view kAfterSettings = "LanguageSyntaxRelatedSettings";

/// Identities the game has and shows no entry for, with their places in its list.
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
};

/// The parts of an entry's words, in the second half of their identifiers.
inline constexpr std::uint64_t kTitle = 1;
inline constexpr std::uint64_t kDescriptions = 0x10;
inline constexpr std::uint64_t kNames = 0x20;

/// Which inputs and outputs of the two nodes belong to the first identity.
inline constexpr std::uint32_t kFirstInput = 2;
inline constexpr std::uint32_t kFirstOutput = 3;
/// Where the script's node for a press to either side sends the experience setting.
inline constexpr std::size_t kExperienceOutput = 4;
inline constexpr std::int16_t kExperienceLess = 244;
inline constexpr std::int16_t kExperienceMore = 119;
/// Where the script's node for a confirmed reset sends each section.
struct Reset {
  std::uint64_t output;
  std::int16_t node;
  SettingsMenu::Section section;
};
inline constexpr std::array kResets{
    Reset{.output = 4, .node = 146, .section = SettingsMenu::Section::Controls},
    Reset{.output = 8, .node = 149, .section = SettingsMenu::Section::Interface},
};
/// The script's node that plays the sound of a changed setting, and its input for a change.
inline constexpr std::int16_t kSoundNode = 545;
inline constexpr std::int16_t kSoundInput = 22;

inline constexpr std::uint64_t kPins = 0x20;
inline constexpr std::uint64_t kNodeType = 0x28;
inline constexpr std::uint64_t kDataKind = 0x1E;
inline constexpr std::uint16_t kKindMask = 0xFFF;
inline constexpr std::uint16_t kInteger = 2;
inline constexpr std::uint64_t kDataFlags = 0x1F;
inline constexpr std::uint8_t kElsewhere = 0x10;

template <typename Value> Value read(std::uint64_t address) {
  Value value{};
  std::memcpy(&value, reinterpret_cast<const void *>(address), sizeof(value)); // NOLINT(performance-no-int-to-ptr)
  return value;
}

/// The data a pin points to, which may itself only name another place.
std::uint64_t data_of(std::uint64_t pin) {
  return (read<std::uint8_t>(pin + kDataFlags) & kElsewhere) != 0 ? read<std::uint64_t>(pin) : pin;
}

std::uint64_t text_of(std::size_t entry, std::uint64_t part) {
  return static_cast<std::uint64_t>(entry + 1) << 32U | part;
}

std::string text_line(std::size_t entry, std::uint64_t part) {
  return std::format(
      R"("contextComment = \"\", enabled = true, guid = #{:016X}{:016X}, lineVersion = 0, maxLength = 60, )"
      R"(sectionId = 2005, text = \"\"")",
      GameText::kPort,
      text_of(entry, part));
}

} // namespace

SettingsMenu::SettingsMenu(switchport::Game &game, std::vector<Entry> entries) : entries_(std::move(entries)) {
  if (entries_.size() > kIdentities.size()) {
    throw std::invalid_argument("the game's settings screen has no room for so many entries");
  }
  changed_.first = {.node = kSoundNode, .input = kSoundInput};
  const std::uint64_t base = known_program(game).base;
  identity_type_ = base + symbols::main::setting_identity_type_methods;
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
                         0xB9000BE8U, // str w8, [sp, #8]
                         0x8B284E68U, // add x8, x19, w8, uxtw #3
                         0xF9401101U, // ldr x1, [x8, #0x20]
                         0xB4000101U, // cbz x1, the last three
                         0xF9401260U, // ldr x0, [x19, #0x20]
                         arm64::page_of(17, code, copy),
                         arm64::add_offset_of(17, copy),
                         0xD63F0220U, // blr x17
                         arm64::page_of(17, code, value),
                         arm64::add_offset_of(17, value),
                         0xD63F0220U, // blr x17
                         arm64::page_of(16, code, picked),
                         arm64::add_offset_of(16, picked),
                         arm64::jump(16),
                     });
  process.write_code(pick, std::array{arm64::page_of(16, pick, code), arm64::jump(16)});

  const std::uint64_t wires = base + symbols::main::script_enum_impulse_wires;
  const std::uint64_t next = wires + 2 * sizeof(std::uint32_t);
  const std::uint64_t press_code = process.add_page();
  const std::uint64_t pressed = process.expose("setting pressed", [this](switchport::cpu::Core &core) {
    press(core);
  });
  process.write_code(press_code,
                     std::array{
                         0x8B160E68U, // add x8, x19, x22, lsl #3
                         0xF9401114U, // ldr x20, [x8, #0x20]
                         arm64::page_of(17, press_code, pressed),
                         arm64::add_offset_of(17, pressed),
                         0xD63F0220U, // blr x17
                         arm64::page_of(16, press_code, next),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  process.write_code(wires, std::array{arm64::page_of(16, wires, press_code), arm64::jump(16)});
}

std::vector<DataPages::Rule> SettingsMenu::list_rules() const {
  std::vector<DataPages::Rule> rules;
  for (const Section section : {Section::Controls, Section::Interface}) {
    rules.push_back(
        {.size = kPages.at(static_cast<std::size_t>(section)).size, .edit = [this, section](std::span<char> page) {
           add_entries(page, section);
         }});
  }
  return rules;
}

GameText::Texts SettingsMenu::texts() const {
  GameText::Texts texts;
  for (std::size_t entry = 0; entry < entries_.size(); ++entry) {
    texts.emplace(text_of(entry, kTitle), entries_[entry].title);
    for (std::size_t choice = 0; choice < entries_[entry].choices.size(); ++choice) {
      texts.emplace(text_of(entry, kDescriptions + choice), entries_[entry].choices[choice].description);
      texts.emplace(text_of(entry, kNames + choice), entries_[entry].choices[choice].name);
    }
  }
  return texts;
}

void SettingsMenu::add_entries(std::span<char> page, Section section) const {
  const ListPage &known = kPages.at(static_cast<std::size_t>(section));
  const std::string_view whole(page.data(), page.size());
  if (whole.substr(known.place, known.category.size()) != known.category) {
    return;
  }
  std::string text(whole);
  const std::size_t list = text.find('{', text.find(kEntries, known.place));
  std::string added;
  std::size_t count = 0;
  for (std::size_t entry = 0; entry < entries_.size(); ++entry) {
    if (entries_[entry].section != section) {
      continue;
    }
    ++count;
    const std::size_t choices = entries_[entry].choices.size();
    added += std::format("\r\nSelectorSettingComponent Port{0} < uid=5350524B0000000200000000{0:08X} >\r\n{{\r\n"
                         "myIdentity {1}\r\nmyTitle {2}\r\nmyGaugeNumber {3}\r\n",
                         entry + 1,
                         kIdentities.at(entry).name,
                         text_line(entry, kTitle),
                         choices);
    for (const auto &[name, part] :
         {std::pair("myGaugeDescriptions", kDescriptions), std::pair("myActiveTexts", kNames)}) {
      added += std::format("{}\r\n{{\r\n", name);
      for (std::size_t choice = 0; choice < choices; ++choice) {
        added += std::format("varmap C{} {}\r\n", choice, text_line(entry, part + choice));
      }
      added += "}\r\n";
    }
    added += '}';
  }
  text.insert(list + 1, added);
  for (std::size_t note = 0; text.size() > page.size();) {
    note = text.find(kNote, note);
    if (note >= text.find(kAfterSettings)) {
      break;
    }
    note += kNote.size();
    text.erase(note, text.find(kNoteEnd, note) - note);
  }
  // Then the words of the game's own cards, which the player's language has anyway.
  for (std::size_t words = 0; text.size() > page.size();) {
    words = text.find(kWords, words);
    if (words >= text.find(kAfterSettings)) {
      break;
    }
    words += kWords.size();
    text.erase(words, text.find(kWordsEnd, words) - words);
  }
  if (text.size() > page.size()) {
    // The carriage returns have to stay: without them the game drops the whole list.
    std::erase(text, '\t');
  }
  if (text.size() > page.size()) {
    lucent::warn("settings", "no room for the port's settings in the game's list");
    return;
  }
  text.resize(page.size(), '\n');
  std::ranges::copy(text, page.begin());
  lucent::info("settings", "{} settings of the port are in the game's list", count);
}

const SettingsMenu::Entry *SettingsMenu::entry_at(std::uint32_t place) const {
  const auto known = std::span(kIdentities).first(entries_.size());
  const auto found = std::ranges::find(known, place, &Identity::place);
  return found == known.end() ? nullptr : &entries_[static_cast<std::size_t>(found - known.begin())];
}

void SettingsMenu::pick_value(switchport::cpu::Core &core) const {
  const Entry *entry = entry_at(read<std::uint32_t>(core.sp() + 8) - kFirstInput);
  if (entry == nullptr) {
    return;
  }
  const std::uint64_t output = read<std::uint64_t>(core.x(19) + kPins);
  if (read<std::uint64_t>(read<std::uint64_t>(core.x(20) + kNodeType)) != identity_type_ ||
      (read<std::uint16_t>(output + kDataKind) & kKindMask) != kInteger) {
    return;
  }
  const auto chosen = static_cast<std::int32_t>(entry->chosen());
  std::memcpy(reinterpret_cast<void *>(data_of(output)), &chosen, sizeof(chosen)); // NOLINT(performance-no-int-to-ptr)
}

void SettingsMenu::press(switchport::cpu::Core &core) {
  reset(core);
  const Entry *entry = entry_at(static_cast<std::uint32_t>(core.x(22)) - kFirstOutput);
  const std::uint64_t experience = read<std::uint64_t>(core.x(19) + kPins + kExperienceOutput * sizeof(std::uint64_t));
  if (entry == nullptr || experience == 0) {
    return;
  }
  const auto target = read<std::int16_t>(data_of(experience));
  if (target != kExperienceLess && target != kExperienceMore) {
    return;
  }
  const std::size_t chosen = entry->chosen();
  if (target == kExperienceLess ? chosen == 0 : chosen + 1 >= entry->choices.size()) {
    return;
  }
  entry->choose(target == kExperienceLess ? chosen - 1 : chosen + 1);
  core.set_x(20, reinterpret_cast<std::uint64_t>(&changed_));
}

void SettingsMenu::reset(const switchport::cpu::Core &core) const {
  const auto known = std::ranges::find(kResets, core.x(22), &Reset::output);
  if (known == kResets.end() || read<std::int16_t>(data_of(core.x(20))) != known->node) {
    return;
  }
  for (const Entry &entry : entries_) {
    if (entry.section == known->section) {
      entry.reset();
    }
  }
}

} // namespace sparks

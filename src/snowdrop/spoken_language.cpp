#include "snowdrop/spoken_language.h"

#include "snowdrop/guest_value.h"

#include <lucent/log.h>

#include <optional>
#include <string_view>

namespace sparks::snowdrop {

namespace {

/// The module keeps three languages, those of texts, subtitles and voices, in groups of three numbers.
constexpr std::uint32_t kKinds = 3;
constexpr std::uint64_t kNumber = sizeof(std::int32_t);
constexpr std::uint64_t kChosen = 0x18;
constexpr std::uint64_t kForced = 0x24;
constexpr std::int32_t kNone = -1;

/// The list of languages: a number and for each kind whether the game has it.
constexpr std::uint64_t kLanguages = 0x40;
constexpr std::uint64_t kLanguageBytes = 0x58;
constexpr std::uint64_t kLanguageNumber = 0x8;
constexpr std::uint64_t kLanguageKinds = 0x24;

/// The list of the console's names: a number and its name.
constexpr std::uint64_t kNames = 0x60;
constexpr std::uint64_t kNameBytes = 0x18;
constexpr std::uint64_t kNameText = 0x8;
/// A text of the engine is a pointer when its last byte is set, else the characters themselves.
constexpr std::uint64_t kTextIsPointer = 0xF;

/// Lists are a pointer and a count.
std::uint64_t entry_of(std::uint64_t list, std::uint64_t bytes, std::uint32_t index) {
  return read_guest<std::uint64_t>(list) + bytes * index;
}
std::uint32_t entries_of(std::uint64_t list) {
  return read_guest<std::uint32_t>(list + sizeof(std::uint64_t));
}

std::string_view text_at(std::uint64_t place) {
  const std::uint64_t text =
      read_guest<std::uint8_t>(place + kTextIsPointer) != 0 ? read_guest<std::uint64_t>(place) : place;
  return reinterpret_cast<const char *>(text); // NOLINT(performance-no-int-to-ptr)
}

/// One of the engine's languages, for texts, subtitles or voices.
struct Speech {
  std::int32_t number;
  std::uint32_t kind;
};

bool speaks(std::uint64_t module, Speech speech) {
  for (std::uint32_t index = 0; index < entries_of(module + kLanguages); ++index) {
    const std::uint64_t language = entry_of(module + kLanguages, kLanguageBytes, index);
    if (read_guest<std::int32_t>(language + kLanguageNumber) == speech.number) {
      return read_guest<std::uint8_t>(language + kLanguageKinds + speech.kind) != 0;
    }
  }
  return false;
}

/// As the engine finds the console's language at its start: the same name, else the first that the code starts with,
/// such as "en" for "en-US".
std::optional<std::int32_t> number_of(std::uint64_t module, std::string_view code, std::uint32_t kind) {
  std::optional<std::int32_t> close;
  for (std::uint32_t index = 0; index < entries_of(module + kNames); ++index) {
    const std::uint64_t entry = entry_of(module + kNames, kNameBytes, index);
    const std::string_view name = text_at(entry + kNameText);
    const auto number = read_guest<std::int32_t>(entry);
    if (name.empty() || !code.starts_with(name) || !speaks(module, {.number = number, .kind = kind})) {
      continue;
    }
    if (name == code) {
      return number;
    }
    if (!close) {
      close = number;
    }
  }
  return close;
}

} // namespace

void SpokenLanguage::set(const std::string &code) const {
  const auto place_of_module = read_guest<std::uint64_t>(module_);
  const std::uint64_t module = place_of_module == 0 ? 0 : read_guest<std::uint64_t>(place_of_module);
  if (module == 0) {
    lucent::warn("engine", "cannot speak {}: the game has not loaded its languages", code);
    return;
  }
  bool found = false;
  for (std::uint32_t kind = 0; kind < kKinds; ++kind) {
    const std::optional<std::int32_t> number = number_of(module, code, kind);
    if (!number) {
      continue;
    }
    const std::uint64_t place = module + kind * kNumber;
    if (read_guest<std::int32_t>(place + kForced) != kNone) {
      write_guest(place + kForced, *number);
    }
    write_guest(place + kChosen, *number);
    found = true;
  }
  if (found) {
    lucent::info("engine", "speaks {} from now on", code);
  } else {
    lucent::warn("engine", "the game has no language {}", code);
  }
}

} // namespace sparks::snowdrop

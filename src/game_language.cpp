#include "game_language.h"

#include "switchport/host/window.h"

#include <algorithm>

namespace sparks {

std::vector<std::string> wanted_languages(long chosen) {
  const auto language = std::ranges::find(kGameLanguages, chosen, &GameLanguage::number);
  if (language == kGameLanguages.end()) {
    return switchport::host::preferred_languages();
  }
  return {std::string(language->code)};
}

} // namespace sparks

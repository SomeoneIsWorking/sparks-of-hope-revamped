#include "game_text.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"
#include "switchport/cpu/core.h"

#include <main_symbols.hpp>

#include <array>
#include <cstring>
#include <utility>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

GameText::GameText(switchport::Game &game, Texts texts) : texts_(std::move(texts)) {
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  const std::uint64_t found = base + symbols::main::localization_text_found;
  const std::uint64_t assign = base + symbols::main::string_assign;
  const std::uint64_t next = found + 2 * sizeof(std::uint32_t);
  const std::uint64_t code = process.add_page();
  const std::uint64_t host = process.expose("text found", [this](switchport::cpu::Core &core) {
    std::array<std::uint64_t, 2> identifier{};
    const auto *at = reinterpret_cast<const void *>(core.x(21)); // NOLINT(performance-no-int-to-ptr)
    std::memcpy(identifier.data(), at, sizeof(identifier));
    if (identifier[0] != kPort) {
      return;
    }
    if (const auto text = texts_.find(identifier[1]); text != texts_.end()) {
      std::string made = text->second();
      const std::scoped_lock lock(mutex_);
      std::string &last = last_[&core];
      last = std::move(made);
      core.set_x(1, reinterpret_cast<std::uint64_t>(last.c_str()));
    }
  });
  process.write_code(code,
                     std::array{
                         arm64::page_of(17, {code, host}),
                         arm64::add_offset_of(17, host),
                         0xD63F0220U, // blr x17
                         0xAA1303E0U, // mov x0, x19
                         arm64::page_of(17, {code, assign}),
                         arm64::add_offset_of(17, assign),
                         0xD63F0220U, // blr x17
                         arm64::page_of(16, {code, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  process.write_code(found, std::array{arm64::page_of(16, {found, code}), arm64::jump(16)});
}

} // namespace sparks::sparks_of_hope

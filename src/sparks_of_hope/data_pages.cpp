#include "data_pages.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"
#include "switchport/cpu/core.h"

#include <main_symbols.hpp>

#include <array>
#include <cstring>
#include <utility>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// What the code below keeps on the stack of the function it is in.
struct Unpacked {
  std::uint64_t output = 0;
  std::uint64_t size = 0;
};

} // namespace

DataPages::DataPages(switchport::Game &game, std::vector<Rule> rules) : rules_(std::move(rules)) {
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();
  const std::uint64_t call = base + symbols::main::sdf_unpack_zstd_call;
  const std::uint64_t unpack = base + symbols::main::sdf_unpack_zstd;
  const std::uint64_t back = base + symbols::main::sdf_unpack_return;
  const std::uint64_t code = process.add_page();
  const std::uint64_t host = process.expose("page unpacked", [this](switchport::cpu::Core &core) {
    Unpacked page;
    std::memcpy(&page, reinterpret_cast<const void *>(core.sp()), sizeof(page)); // NOLINT(performance-no-int-to-ptr)
    unpacked(page.output, page.size);
  });
  // The game ends its function in the unpacker; this returns here first, while no other thread knows the page yet.
  process.write_code(code,
                     std::array{
                         0x2A0403E4U, // mov w4, w4
                         0xA90013E3U, // stp x3, x4, [sp]
                         0xAA0103E0U, // mov x0, x1
                         0x2A1403E1U, // mov w1, w20
                         0xAA0303E2U, // mov x2, x3
                         0x2A0403E3U, // mov w3, w4
                         0xAA1303E4U, // mov x4, x19
                         arm64::page_of(17, {code, unpack}),
                         arm64::add_offset_of(17, unpack),
                         0xD63F0220U, // blr x17
                         0xF9000BE0U, // str x0, [sp, #16]
                         arm64::page_of(17, {code, host}),
                         arm64::add_offset_of(17, host),
                         0xD63F0220U, // blr x17
                         0xF9400BE0U, // ldr x0, [sp, #16]
                         arm64::page_of(16, {code, back}),
                         arm64::add_offset_of(16, back),
                         arm64::jump(16),
                     });
  process.write_code(call, std::array{arm64::page_of(16, {call, code}), arm64::jump(16)});
}

void DataPages::unpacked(std::uint64_t page, std::size_t size) const {
  for (const Rule &rule : rules_) {
    if (rule.size == size) {
      rule.edit({reinterpret_cast<char *>(page), size}); // NOLINT(performance-no-int-to-ptr)
    }
  }
}

} // namespace sparks::sparks_of_hope

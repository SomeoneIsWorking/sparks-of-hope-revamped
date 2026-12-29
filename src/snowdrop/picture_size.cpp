#include "snowdrop/picture_size.h"

#include "player_options.h"
#include "snowdrop/guest_value.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>

#include <array>

namespace sparks::snowdrop {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// The engine's own limit, for pictures of `kConsoleLines`.
constexpr std::uint64_t kRenderTargetBytes = 300U << 20U;
constexpr std::uint32_t kCall = 0xD63F0220U; // blr x17
constexpr std::uint32_t kNothing = 0xD503201FU;
constexpr std::uint64_t kInstruction = sizeof(std::uint32_t);

void go_to(switchport::kernel::Process &process, std::uint64_t place, std::uint64_t page) {
  process.write_code(place, std::array{arm64::page_of(16, {place, page}), arm64::jump(16)});
}

} // namespace

Pictures pictures_of(long lines) {
  // To the nearest even number, so a window of 1366x768 gets its own size.
  return {.width = static_cast<std::uint16_t>((lines * 16 + 9) / 18 * 2), .height = static_cast<std::uint16_t>(lines)};
}

std::uint32_t most_render_target_bytes() {
  return static_cast<std::uint32_t>(kRenderTargetBytes * kMostLines * kMostLines / (kConsoleLines * kConsoleLines));
}

PictureSize::PictureSize(switchport::kernel::Process &process, const Places &places, long lines)
    : places_(places), lines_(lines) {
  lucent::info("engine", "pictures of {} lines", lines);
  own_scene_part(process, places);
  use_second_size(process, places);
  change_between_pictures(process, places);
}

void PictureSize::set(long lines) {
  if (lines == lines_) {
    return;
  }
  lines_ = lines;
  lucent::info("engine", "pictures of {} lines from now on", lines);
  const Pictures size = pictures_of(lines);
  wanted_ = std::uint64_t{size.height} << 32U | size.width;
}

void PictureSize::set_scene(float part) {
  if (scene_.exchange(part) != part) {
    lucent::info("engine", "scenes at {:.0f}% of the picture from now on", part * 100);
    scene_waits_ = true;
  }
}

void PictureSize::own_scene_part(switchport::kernel::Process &process, const Places &places) {
  // The engine asks for its own part, five sixths, whenever it looks for the dock.
  process.replace(places.set_scene, "part of the picture for scenes", [this](switchport::cpu::Core &) {
    write_scene_part();
  });
}

void PictureSize::write_scene_part() const {
  const float part = scene_;
  write_guest(read_guest<std::uint64_t>(places_.scene_part), part);
  write_guest(read_guest<std::uint64_t>(places_.scene_is_smaller), static_cast<std::uint8_t>(part != 1));
  write_guest(read_guest<std::uint64_t>(places_.scene_changed), std::uint8_t{1});
}

void PictureSize::use_second_size(switchport::kernel::Process &process, const Places &places) const {
  const std::uint64_t code = process.add_page();
  const std::uint64_t next = places.made + 2 * kInstruction;
  process.write_code(code,
                     std::array{
                         read_guest<std::uint32_t>(places.made),
                         0xF81F0FE0U, // str x0, [sp, #-0x10]!
                         arm64::page_of(17, {code, places.set_second}),
                         arm64::add_offset_of(17, places.set_second),
                         kCall,
                         0xF84107E0U, // ldr x0, [sp], #0x10
                         arm64::move(1, 1),
                         arm64::page_of(17, {code, places.use_second}),
                         arm64::add_offset_of(17, places.use_second),
                         kCall,
                         arm64::page_of(16, {code, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  go_to(process, places.made, code);
  process.write_code(places.docked, std::array{arm64::move(1, 1)});
}

std::uint64_t PictureSize::make_change(switchport::kernel::Process &process, const Places &places, std::uint64_t size) {
  const std::uint64_t code = process.add_page();
  process.write_code(code,
                     std::array{
                         0xA9BE7BFDU, // stp x29, x30, [sp, #-0x20]!
                         0xF9000BF3U, // str x19, [sp, #0x10]
                         arm64::page_of(17, {code, places.current}),
                         arm64::add_offset_of(17, places.current),
                         kCall,
                         0xAA0003F3U, // mov x19, x0
                         arm64::page_of(1, {code, size}),
                         arm64::add_offset_of(1, size),
                         places.takes_address ? kNothing : 0xF9400021U, // ldr x1, [x1]
                         arm64::page_of(17, {code, places.set_second}),
                         arm64::add_offset_of(17, places.set_second),
                         kCall,
                         // Neither size counts as shown, so the window is made anew.
                         arm64::move(8, 2),
                         0x3909E668U, // strb w8, [x19, #0x279]
                         0xAA1303E0U, // mov x0, x19
                         arm64::move(1, 1),
                         arm64::page_of(17, {code, places.use_second}),
                         arm64::add_offset_of(17, places.use_second),
                         kCall,
                         0xAA1303E0U, // mov x0, x19
                         arm64::page_of(17, {code, places.take_picture}),
                         arm64::add_offset_of(17, places.take_picture),
                         kCall,
                         0xF9400BF3U, // ldr x19, [sp, #0x10]
                         0xA8C27BFDU, // ldp x29, x30, [sp], #0x20
                         0xD65F03C0U, // ret
                     });
  return code;
}

void PictureSize::change_between_pictures(switchport::kernel::Process &process, const Places &places) {
  const std::uint64_t size = process.add_page();
  const std::uint64_t name = size + sizeof(std::uint64_t);
  write_guest(name, std::to_array("ResolutionChange"));
  const std::uint64_t change = make_change(process, places, size);
  const std::uint64_t wanted = process.expose("picture size", [this, size](switchport::cpu::Core &core) {
    if (scene_waits_.exchange(false)) {
      write_scene_part();
    }
    const std::uint64_t value = wanted_.exchange(0);
    if (value != 0) {
      write_guest(size, value);
    }
    core.set_x(1, value);
  });
  const std::uint64_t code = process.add_page();
  const std::uint64_t next = places.turn + 2 * kInstruction;
  process.write_code(code,
                     std::array{
                         0xA9B87BFDU, // stp x29, x30, [sp, #-0x80]!
                         0xF9000BE0U, // str x0, [sp, #0x10]
                         arm64::page_of(17, {code, wanted}),
                         arm64::add_offset_of(17, wanted),
                         kCall,
                         0xB40004E1U, // cbz x1, done
                         // The picture of the turn before is drawn but not shown yet.
                         arm64::page_of(17, {code, places.open}),
                         arm64::add_offset_of(17, places.open),
                         kCall,
                         arm64::page_of(17, {code, places.pending}),
                         arm64::add_offset_of(17, places.pending),
                         kCall,
                         0x360000C0U, // tbz w0, #0, past the sending
                         arm64::move(0, 1),
                         arm64::move(1, 0),
                         arm64::page_of(17, {code, places.send}),
                         arm64::add_offset_of(17, places.send),
                         kCall,
                         arm64::page_of(17, {code, places.close}),
                         arm64::add_offset_of(17, places.close),
                         kCall,
                         // A function object: what it holds, its operations at 0x38, the function at 0x40.
                         arm64::page_of(9, {code, places.plain_function}),
                         arm64::add_offset_of(9, places.plain_function),
                         0xF9400129U, // ldr x9, [x9]
                         arm64::page_of(10, {code, change}),
                         arm64::add_offset_of(10, change),
                         0xA905ABE9U, // stp x9, x10, [sp, #0x58]
                         0xF90037FFU, // str xzr, [sp, #0x68]
                         0x910083E0U, // add x0, sp, #0x20
                         arm64::move(1, 0),
                         0x9101C3E8U, // add x8, sp, #0x70
                         arm64::page_of(17, {code, places.queue}),
                         arm64::add_offset_of(17, places.queue),
                         kCall,
                         0xF9403BE0U, // ldr x0, [sp, #0x70]
                         arm64::page_of(1, {code, name}),
                         arm64::add_offset_of(1, name),
                         arm64::page_of(17, {code, places.wait}),
                         arm64::add_offset_of(17, places.wait),
                         kCall,
                         0xF9403BE0U, // ldr x0, [sp, #0x70]
                         arm64::page_of(17, {code, places.release}),
                         arm64::add_offset_of(17, places.release),
                         kCall,
                         0xF9400BE0U, // done: ldr x0, [sp, #0x10]
                         0xA8C87BFDU, // ldp x29, x30, [sp], #0x80
                         read_guest<std::uint32_t>(places.turn),
                         read_guest<std::uint32_t>(places.turn + kInstruction),
                         arm64::page_of(16, {code, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  go_to(process, places.turn, code);
}

} // namespace sparks::snowdrop

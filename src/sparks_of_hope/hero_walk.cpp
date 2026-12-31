#include "hero_walk.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstring>
#include <utility>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// Where the program compares a hero's speed with the limits of its walks.
constexpr std::array kChoices{
    symbols::main::hero_lead_walk_choice, symbols::main::hero_lead_stop_choice, symbols::main::hero_follow_walk_choice};

constexpr float kConsoleRate = 30.0F;
/// More than the game ever has at once; places of heroes that are gone go with the rest.
constexpr std::size_t kMostHeroes = 256;

constexpr std::size_t kHeroRegister = 19;
constexpr std::size_t kSpeedRegister = 8;

/// The place of a choice, and the function that goes before it.
struct Joining {
  std::uint64_t place;
  std::uint64_t take_mean;
};

void join(switchport::kernel::Process &process, const Joining &joining) {
  const auto [place, take_mean] = joining;
  std::array<std::uint32_t, 3> moved{};
  const std::uint64_t next = place + sizeof(moved);
  std::memcpy(moved.data(), reinterpret_cast<const void *>(place), sizeof(moved)); // NOLINT(performance-no-int-to-ptr)
  const std::uint64_t page = process.add_page();
  process.write_code(page,
                     std::array{
                         arm64::page_of(16, {.place = page, .target = take_mean}),
                         arm64::add_offset_of(16, take_mean),
                         0xD63F0200U, // blr x16
                         moved[0],
                         moved[1],
                         moved[2],
                         arm64::page_of(16, {.place = page, .target = next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  process.write_code(place,
                     std::array{arm64::page_of(16, {.place = place, .target = page}),
                                arm64::add_offset_of(16, page),
                                arm64::jump(16)});
}

} // namespace

HeroWalk::HeroWalk(switchport::Game &game)
    : limit_(known_program(game, kBuild).base + symbols::main::g_fps_option_most) {
  switchport::kernel::Process &process = game.process();
  const std::uint64_t mean = process.expose("the mean speed of a hero", [this](switchport::cpu::Core &core) {
    take_mean(core);
  });
  for (const std::uint64_t choice : kChoices) {
    join(process, {.place = known_program(game, kBuild).base + choice, .take_mean = mean});
  }
}

float HeroWalk::remember(std::uint64_t hero, float speed) {
  const std::lock_guard lock(mutex_);
  if (last_.size() >= kMostHeroes) {
    last_.clear();
  }
  return std::exchange(last_.try_emplace(hero, speed).first->second, speed);
}

void HeroWalk::take_mean(switchport::cpu::Core &core) {
  auto &limit = *reinterpret_cast<float *>(limit_); // NOLINT(performance-no-int-to-ptr)
  if (std::atomic_ref(limit).load(std::memory_order_relaxed) <= kConsoleRate) {
    return;
  }
  switchport::cpu::Vector value = core.v(kSpeedRegister);
  const float speed = std::bit_cast<float>(static_cast<std::uint32_t>(value[0]));
  const float before = remember(core.x(kHeroRegister), speed);
  value[0] = std::bit_cast<std::uint32_t>((speed + before) / 2.0F);
  core.set_v(kSpeedRegister, value);
}

} // namespace sparks::sparks_of_hope

#include "opening.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>
#include <main_symbols.hpp>

#include <array>
#include <atomic>
#include <cstddef>
#include <span>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// An entry of a runner's queue: a node and when it wakes, by the runner's clock.
struct Waking {
  std::uint32_t node;
  std::uint32_t unused;
  std::int64_t due;
};

struct Runner {
  std::array<std::uint8_t, 0x40> before;
  Waking *waking;
  std::uint32_t waking_count;
};
static_assert(offsetof(Runner, waking_count) == 0x48);

/// What a delay node keeps of each impulse it holds back.
struct HeldBack {
  std::int64_t due;
  std::int64_t since;
};

struct DelayNode {
  std::array<std::uint8_t, 0x20> before;
  std::uint64_t runner;
  std::uint32_t number;
  std::uint32_t between;
  HeldBack *held_back;
  std::uint32_t held_back_count;
};
static_assert(offsetof(DelayNode, held_back) == 0x30);

constexpr std::size_t kDuration = 19;
constexpr std::size_t kNode = 21;

template <typename T> T &at(std::uint64_t address) {
  return *reinterpret_cast<T *>(address); // NOLINT(performance-no-int-to-ptr)
}

} // namespace

Opening::Opening(switchport::Game &game, const LifeCycle &life) : life_(life), ending_(game.process().add_page()) {
  const std::uint64_t base = known_program(game, kBuild).base;
  switchport::kernel::Process &process = game.process();

  const std::uint64_t wait = base + symbols::main::script_delay_wait;
  const std::uint64_t waits = wait + 2 * sizeof(std::uint32_t);
  const std::uint64_t wait_code = process.add_page();
  const std::uint64_t started = process.expose("delay starts", [this](switchport::cpu::Core &core) {
    start_wait(core);
  });
  process.write_code(wait_code,
                     std::array{
                         arm64::page_of(17, {wait_code, started}),
                         arm64::add_offset_of(17, started),
                         0xD63F0220U, // blr x17
                         0x394162A8U, // ldrb w8, [x21, #0x58]
                         0x7100011FU, // cmp w8, #0
                         arm64::page_of(16, {wait_code, waits}),
                         arm64::add_offset_of(16, waits),
                         arm64::jump(16),
                     });
  process.write_code(wait, std::array{arm64::page_of(16, {wait, wait_code}), arm64::jump(16)});

  const std::uint64_t wake = base + symbols::main::script_runner_wake;
  const std::uint64_t wakes = wake + 2 * sizeof(std::uint32_t);
  const std::uint64_t wake_code = process.add_page();
  const std::uint64_t ends = process.expose("delay ends", [this](switchport::cpu::Core & /*core*/) {
    end_wait();
  });
  process.write_code(wake_code,
                     std::array{
                         arm64::page_of(16, {wake_code, ending_}),
                         0xF9400210U, // ldr x16, [x16]
                         0xEB13021FU, // cmp x16, x19
                         0x54000081U, // b.ne other
                         arm64::page_of(17, {wake_code, ends}),
                         arm64::add_offset_of(17, ends),
                         0xD63F0220U, // blr x17
                         0xB9404A68U, // other: ldr w8, [x19, #0x48]
                         0x7100051FU, // cmp w8, #1
                         arm64::page_of(16, {wake_code, wakes}),
                         arm64::add_offset_of(16, wakes),
                         arm64::jump(16),
                     });
  process.write_code(wake, std::array{arm64::page_of(16, {wake, wake_code}), arm64::jump(16)});
}

void Opening::skip() {
  if (life_.stage() != "starting") {
    return;
  }
  const std::lock_guard lock(mutex_);
  if (!skipped_) {
    lucent::info("opening", "skipped");
    skipped_ = true;
    std::atomic_ref(at<std::uint64_t>(ending_)).store(wait_.runner);
  }
}

void Opening::start_wait(switchport::cpu::Core &core) {
  if (life_.stage() != "starting") {
    return;
  }
  const std::lock_guard lock(mutex_);
  if (skipped_) {
    core.set_x(kDuration, 0);
    return;
  }
  wait_ = {.runner = at<DelayNode>(core.x(kNode)).runner, .node = core.x(kNode)};
}

void Opening::end_wait() {
  const std::lock_guard lock(mutex_);
  const auto &runner = at<Runner>(wait_.runner);
  const auto &node = at<DelayNode>(wait_.node);
  for (Waking &waking : std::span(runner.waking, runner.waking_count)) {
    if (waking.node != node.number) {
      continue;
    }
    waking.due = 0;
    for (HeldBack &held_back : std::span(node.held_back, node.held_back_count)) {
      held_back.due = 0;
    }
    std::atomic_ref(at<std::uint64_t>(ending_)).store(0);
  }
}

} // namespace sparks::sparks_of_hope

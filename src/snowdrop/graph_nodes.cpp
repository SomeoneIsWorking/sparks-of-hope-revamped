#include "snowdrop/graph_nodes.h"

#include "snowdrop/guest_value.h"

#include "switchport/cpu/arm64_code.h"

#include <lucent/log.h>

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace sparks::snowdrop {

namespace arm64 = switchport::cpu::arm64;

namespace {

/// Of the pins of a running node.
inline constexpr std::uint64_t kPins = 0x20;
/// Of a value.
inline constexpr std::uint64_t kValueFlags = 0x1F;
inline constexpr std::uint8_t kElsewhere = 1;
/// The last eight bytes of a value that holds a short text; its letters are the first ones.
inline constexpr std::uint64_t kTextKind = 0x0205000100000000;

/// Of a graph, and of what runs it.
inline constexpr std::uint64_t kRunner = 0x78;
inline constexpr std::uint64_t kPlaces = 0x30;
inline constexpr std::uint64_t kPlaceBytes = 8;
inline constexpr std::uint64_t kPlaceCount = 4;
inline constexpr std::uint64_t kRecords = 0x58;

/// The method that runs a node.
inline constexpr std::size_t kRun = 0x78 / sizeof(std::uint64_t);

using Work = std::function<void(NodePins &)>;

Work both(Work first, Work second) {
  if (!first || !second) {
    return first ? first : second;
  }
  return [first = std::move(first), second = std::move(second)](NodePins &pins) {
    first(pins);
    second(pins);
  };
}

/// Adds another change of the same node.
void join(NodeChange &change, NodeChange more) {
  if (change.text && more.text) {
    throw std::logic_error("two parts of the port give the same node its text");
  }
  change.before = both(std::move(change.before), std::move(more.before));
  change.after = both(std::move(change.after), std::move(more.after));
  change.text = change.text ? std::move(change.text) : std::move(more.text);
}

} // namespace

std::uint64_t NodePins::value_at(std::size_t pin) const {
  return read_guest<std::uint64_t>(pins_ + kPins + pin * sizeof(std::uint64_t));
}

std::uint64_t NodePins::data_at(std::size_t pin) const {
  const std::uint64_t value = value_at(pin);
  return (read_guest<std::uint8_t>(value + kValueFlags) & kElsewhere) != 0 ? read_guest<std::uint64_t>(value) : value;
}

std::int32_t NodePins::number(std::size_t pin) const {
  return read_guest<std::int32_t>(data_at(pin));
}

bool NodePins::flag(std::size_t pin) const {
  return read_guest<std::uint8_t>(data_at(pin)) != 0;
}

void NodePins::set_number(std::size_t pin, std::int32_t number) {
  write_guest(value_at(pin), number);
}

void NodePins::set_flag(std::size_t pin, bool flag) {
  write_guest(value_at(pin), static_cast<std::uint8_t>(flag ? 1 : 0));
}

void NodePins::show_number(std::size_t pin, std::int32_t number) {
  write_guest(put_stand_in(pin), number);
}

void NodePins::show_text(std::size_t pin, std::string_view text) {
  if (text.size() > kLongestShown) {
    throw std::invalid_argument("the text is too long to show in a value");
  }
  const std::uint64_t stand_in = put_stand_in(pin);
  stand_in_ = {0, 0, 0, kTextKind};
  std::ranges::copy(text, reinterpret_cast<char *>(stand_in)); // NOLINT(performance-no-int-to-ptr)
}

void NodePins::move_up(float lines) {
  const std::uint64_t height = value_at(0) + sizeof(float);
  write_guest(height, read_guest<float>(height) + lines);
}

std::uint64_t NodePins::put_stand_in(std::size_t pin) {
  stand_in_ = read_guest<Value>(value_at(pin));
  const auto stand_in = reinterpret_cast<std::uint64_t>(&stand_in_);
  const std::uint32_t flags = read_guest<std::uint8_t>(stand_in + kValueFlags);
  write_guest(stand_in + kValueFlags, static_cast<std::uint8_t>(flags & ~std::uint32_t{kElsewhere}));
  write_guest(pins_ + kPins + pin * sizeof(std::uint64_t), stand_in);
  return stand_in;
}

GraphNodes::GraphNodes(switchport::Game &game, const Program &program, std::vector<NodeChange> changes) {
  changes_.reserve(changes.size());
  for (NodeChange &change : changes) {
    const auto same = std::ranges::find_if(changes_, [&](const Changed &known) {
      return known.change.nodes == change.nodes && known.change.node == change.node;
    });
    if (same == changes_.end()) {
      changes_.emplace_back().change = std::move(change);
    } else {
      join(same->change, std::move(change));
    }
  }

  switchport::kernel::Process &process = game.process();
  run_ = process.add_page();
  const std::uint64_t first = process.expose("node starts", &GraphNodes::before);
  const std::uint64_t last = process.expose("node ends", &GraphNodes::after);
  process.write_code(run_,
                     std::array{
                         0xA9BE7BFDU, // stp x29, x30, [sp, #-0x20]!
                         0xA90107E0U, // stp x0, x1, [sp, #0x10]
                         arm64::page_of(17, {run_, first}),
                         arm64::add_offset_of(17, first),
                         0xD63F0220U, // blr x17, x9 is the node's own method
                         0xD63F0120U, // blr x9
                         0xA94107E0U, // ldp x0, x1, [sp, #0x10]
                         arm64::page_of(17, {run_, last}),
                         arm64::add_offset_of(17, last),
                         0xD63F0220U, // blr x17, x9 says whether the letters at x1 go to the text at x0
                         0xB4000089U, // cbz x9, done
                         arm64::page_of(17, {run_, program.string_assign}),
                         arm64::add_offset_of(17, program.string_assign),
                         0xD63F0220U, // blr x17
                         0xA8C27BFDU, // done: ldp x29, x30, [sp], #0x20
                         0xD65F03C0U, // ret
                     });

  const std::uint64_t code = process.add_page();
  const std::uint64_t made = process.expose("graph loaded", [this](const switchport::cpu::Core &core) {
    nodes_made(core.x(19));
  });
  const std::uint64_t next = program.nodes_made + 2 * sizeof(std::uint32_t);
  process.write_code(code,
                     std::array{
                         arm64::page_of(17, {code, made}),
                         arm64::add_offset_of(17, made),
                         0xD63F0220U, // blr x17
                         0xF9403E68U, // ldr x8, [x19, #0x78]
                         0x2A1F03F5U, // mov w21, wzr
                         arm64::page_of(16, {code, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  process.write_code(program.nodes_made, std::array{arm64::page_of(16, {program.nodes_made, code}), arm64::jump(16)});

  // The engine gives up a node without a state of its own for one that all of its type share. A changed node stays.
  const std::uint64_t keep = process.add_page();
  const std::uint64_t share = program.node_shared + 2 * sizeof(std::uint32_t);
  process.write_code(keep,
                     std::array{
                         0x39455008U, // ldrb w8, [x0, #0x154], whether the type shares one
                         0xF9400329U, // ldr x9, [x25], the node's method table
                         0xF9403D29U, // ldr x9, [x9, #0x78]
                         arm64::page_of(10, {keep, run_}),
                         0xEB0A013FU, // cmp x9, x10
                         0x1A8803E8U, // csel w8, wzr, w8, eq
                         0x34000088U, // cbz w8, own
                         arm64::page_of(16, {keep, share}),
                         arm64::add_offset_of(16, share),
                         arm64::jump(16),
                         arm64::page_of(16, {keep, program.node_kept}), // own:
                         arm64::add_offset_of(16, program.node_kept),
                         arm64::jump(16),
                     });
  process.write_code(program.node_shared, std::array{arm64::page_of(16, {program.node_shared, keep}), arm64::jump(16)});
}

void GraphNodes::nodes_made(std::uint64_t graph) {
  const auto runner = read_guest<std::uint64_t>(graph + kRunner);
  const auto places = read_guest<std::uint64_t>(runner + kPlaces);
  if (places == 0) {
    return;
  }
  const std::size_t nodes = read_guest<std::uint16_t>(places - kPlaceCount);
  const auto records = read_guest<std::uint64_t>(runner + kRecords);
  for (Changed &known : changes_) {
    if (known.change.nodes == nodes) {
      const auto place = read_guest<std::uint32_t>(places + known.change.node * kPlaceBytes);
      take(known, read_guest<std::uint64_t>(records + place));
    }
  }
}

void GraphNodes::take(Changed &change, std::uint64_t node) const {
  if (const auto methods = read_guest<std::uint64_t>(node); methods != change.change.methods) {
    lucent::debug("graph",
                  "node {} of a graph with {} is of another type, with its methods at {:#x}",
                  change.change.node,
                  change.change.nodes,
                  methods);
    return;
  }
  const std::uint64_t table = change.change.methods - sizeof(change.heading);
  change.heading = read_guest<decltype(change.heading)>(table);
  change.methods = read_guest<decltype(change.methods)>(change.change.methods);
  change.run = std::exchange(change.methods.at(kRun), run_);
  write_guest(node, reinterpret_cast<std::uint64_t>(change.methods.data()));
  lucent::debug("graph", "node {} of a graph with {} is changed", change.change.node, change.change.nodes);
}

GraphNodes::Changed &GraphNodes::changed(std::uint64_t node) {
  // NOLINTNEXTLINE(performance-no-int-to-ptr): the method table is the second member
  return *reinterpret_cast<Changed *>(read_guest<std::uint64_t>(node) - sizeof(Changed::heading));
}

void GraphNodes::before(switchport::cpu::Core &core) {
  Changed &node = changed(core.x(0));
  if (node.change.before) {
    NodePins pins(core.x(1), node.stand_in);
    node.change.before(pins);
  }
  core.set_x(9, node.run);
}

void GraphNodes::after(switchport::cpu::Core &core) {
  Changed &node = changed(core.x(0));
  core.set_x(9, 0);
  if (node.change.after) {
    NodePins pins(core.x(1), node.stand_in);
    node.change.after(pins);
  }
  if (!node.change.text) {
    return;
  }
  if (std::optional<std::string> text = node.change.text()) {
    node.text = std::move(*text);
    core.set_x(0, read_guest<std::uint64_t>(core.x(1) + kPins));
    core.set_x(1, reinterpret_cast<std::uint64_t>(node.text.c_str()));
    core.set_x(9, 1);
  }
}

} // namespace sparks::snowdrop

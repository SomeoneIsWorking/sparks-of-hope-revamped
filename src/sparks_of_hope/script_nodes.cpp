#include "script_nodes.h"

#include "snowdrop/guest_value.h"

#include <deque>
#include <set>
#include <utility>

namespace sparks::sparks_of_hope {

using snowdrop::read_guest;

namespace {

/// Of the pins of a running node.
inline constexpr std::uint64_t kPins = 0x20;
inline constexpr std::uint64_t kInstance = 0x828;
/// Of an instance of a script, and of the graph it runs.
inline constexpr std::uint64_t kGraph = 0x40;
inline constexpr std::uint64_t kScript = 0x18;
/// Of a compiled script.
inline constexpr std::uint64_t kNodes = 0xA0;
inline constexpr std::uint64_t kSteps = 0xB0;
inline constexpr std::uint64_t kConstants = 0xB8;
inline constexpr std::uint64_t kRecords = 0xD8;
inline constexpr std::uint64_t kNodeBytes = 0x28;
inline constexpr std::uint64_t kLastStep = 6;
inline constexpr std::uint64_t kStepBytes = 8;
/// Of the record of a step: the pins, as places in the script's constants first, then in its variables.
inline constexpr std::uint64_t kPinCount = 0xA;
inline constexpr std::uint64_t kPinPlaces = 0xC;
/// Of a value; one of the wires kind holds the wires, or a pointer to them when they are many.
inline constexpr std::uint64_t kValueBytes = 0x20;
inline constexpr std::uint64_t kValueCount = 0x18;
inline constexpr std::uint64_t kValueKind = 0x1E;
inline constexpr std::uint64_t kValueFlags = 0x1F;
inline constexpr std::uint16_t kKindMask = 0xFFF;
inline constexpr std::uint8_t kElsewhere = 0x10;
inline constexpr std::uint16_t kInline = 7;

std::uint16_t kind_of(std::uint64_t value) {
  return read_guest<std::uint16_t>(value + kValueKind) & kKindMask;
}

std::vector<ScriptNodes::Wire> wires_at(std::uint64_t value) {
  if ((read_guest<std::uint8_t>(value + kValueFlags) & kElsewhere) != 0) {
    value = read_guest<std::uint64_t>(value);
  }
  std::vector<ScriptNodes::Wire> wires(read_guest<std::uint16_t>(value + kValueCount));
  std::uint64_t at = wires.size() < kInline ? value : read_guest<std::uint64_t>(value);
  for (ScriptNodes::Wire &wire : wires) {
    wire = read_guest<ScriptNodes::Wire>(at);
    at += sizeof(wire);
  }
  return wires;
}

} // namespace

ScriptNodes::ScriptNodes(std::uint64_t pins, std::size_t output)
    : script_(read_guest<std::uint64_t>(
          read_guest<std::uint64_t>(read_guest<std::uint64_t>(pins + kInstance) + kGraph) + kScript)),
      constants_(read_guest<std::uint64_t>(script_ + kConstants)),
      constant_count_(constants_ == 0 ? std::uint16_t{0} : read_guest<std::uint16_t>(constants_ - 0x10)),
      wires_kind_(kind_of(read_guest<std::uint64_t>(pins + kPins + output * sizeof(std::uint64_t)))) {}

std::vector<ScriptNodes::Wire> ScriptNodes::wires_of(std::uint64_t pins, std::size_t pin) {
  const auto value = read_guest<std::uint64_t>(pins + kPins + pin * sizeof(std::uint64_t));
  return value == 0 ? std::vector<Wire>{} : wires_at(value);
}

std::vector<std::vector<ScriptNodes::Wire>> ScriptNodes::outputs(std::int16_t node) const {
  if (node < 0) {
    return {};
  }
  const std::uint64_t entry =
      read_guest<std::uint64_t>(script_ + kNodes) + static_cast<std::uint64_t>(node) * kNodeBytes;
  const std::uint64_t step = read_guest<std::uint16_t>(entry + kLastStep) - 1U;
  const std::uint64_t record =
      read_guest<std::uint64_t>(script_ + kRecords) +
      read_guest<std::uint32_t>(read_guest<std::uint64_t>(script_ + kSteps) + step * kStepBytes);
  std::vector<std::vector<Wire>> outputs(read_guest<std::uint16_t>(record + kPinCount));
  for (std::size_t pin = 0; pin < outputs.size(); ++pin) {
    const auto place = read_guest<std::uint16_t>(record + kPinPlaces + pin * sizeof(std::uint16_t));
    const std::uint64_t value = constants_ + place * kValueBytes;
    if (place < constant_count_ && kind_of(value) == wires_kind_) {
      outputs[pin] = wires_at(value);
    }
  }
  return outputs;
}

std::optional<ScriptNodes::Wire> ScriptNodes::find(const std::vector<Wire> &start, std::size_t pins) const {
  std::deque<Wire> next(start.begin(), start.end());
  std::set<std::int16_t> seen;
  while (!next.empty()) {
    const Wire wire = next.front();
    next.pop_front();
    if (!seen.insert(wire.node).second) {
      continue;
    }
    const auto leads = outputs(wire.node);
    if (leads.size() == pins) {
      return wire;
    }
    for (const auto &wires : leads) {
      next.insert(next.end(), wires.begin(), wires.end());
    }
  }
  return std::nullopt;
}

} // namespace sparks::sparks_of_hope

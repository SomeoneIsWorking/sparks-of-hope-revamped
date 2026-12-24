#pragma once

#include <cstdint>
#include <cstring>

namespace sparks::snowdrop {

/// A value in the program's memory.
template <typename Value> Value read_guest(std::uint64_t address) {
  Value value{};
  std::memcpy(&value, reinterpret_cast<const void *>(address), sizeof(value)); // NOLINT(performance-no-int-to-ptr)
  return value;
}

template <typename Value> void write_guest(std::uint64_t address, const Value &value) {
  std::memcpy(reinterpret_cast<void *>(address), &value, sizeof(value)); // NOLINT(performance-no-int-to-ptr)
}

} // namespace sparks::snowdrop

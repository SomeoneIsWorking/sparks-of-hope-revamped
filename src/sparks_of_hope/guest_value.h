#pragma once

#include <cstdint>
#include <cstring>

namespace sparks::sparks_of_hope {

/// A value in the program's memory.
template <typename Value> Value read_guest(std::uint64_t address) {
  Value value{};
  std::memcpy(&value, reinterpret_cast<const void *>(address), sizeof(value)); // NOLINT(performance-no-int-to-ptr)
  return value;
}

} // namespace sparks::sparks_of_hope

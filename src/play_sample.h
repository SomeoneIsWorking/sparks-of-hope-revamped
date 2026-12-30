#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <optional>
#include <string_view>

namespace sparks {

/// When to have the log get a sample of a frame: twice in a run, once the game is well into play. A game whose stages
/// the port does not know counts from its start.
class PlaySample {
public:
  using Clock = std::chrono::steady_clock;

  /// Whether the time for one has come.
  [[nodiscard]] bool due(std::string_view stage, Clock::time_point now);

private:
  static constexpr std::array<std::chrono::seconds, 2> kAfter{std::chrono::seconds(15), std::chrono::seconds(120)};
  std::optional<Clock::time_point> since_;
  std::size_t taken_ = 0;
};

} // namespace sparks

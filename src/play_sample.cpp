#include "play_sample.h"

namespace sparks {

bool PlaySample::due(std::string_view stage, Clock::time_point now) {
  if (stage != "playing" && stage != "unknown") {
    since_.reset();
    return false;
  }
  if (!since_) {
    since_ = now;
  }
  if (taken_ == kAfter.size() || now - *since_ < kAfter.at(taken_)) {
    return false;
  }
  ++taken_;
  return true;
}

} // namespace sparks

#include "snowdrop/frame_limit.h"

#include <lucent/log.h>

#include <atomic>

namespace sparks::snowdrop {

void FrameLimit::set(float pictures_per_second) {
  auto &option = *reinterpret_cast<float *>(option_); // NOLINT(performance-no-int-to-ptr)
  std::atomic_ref(option).store(pictures_per_second, std::memory_order_relaxed);
  lucent::info("frames", "at most {} pictures a second", pictures_per_second);
}

} // namespace sparks::snowdrop

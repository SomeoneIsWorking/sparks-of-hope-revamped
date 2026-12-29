#pragma once

#include "switchport/nvn/upscaling.h"

namespace sparks::snowdrop {

/// Finds the engine's last pass of a scene, which stretches it to the size of the picture and grades its colors, so
/// that FSR does the stretching. See docs/upscaling.md.
[[nodiscard]] switchport::nvn::Upscaling::FindScene find_scene();

} // namespace sparks::snowdrop

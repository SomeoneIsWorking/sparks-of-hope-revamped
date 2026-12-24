#include "chooser/panels.h"

#include <algorithm>
#include <cmath>

namespace sparks::chooser {

namespace {

inline constexpr float kChosenShare = 0.64F;
/// How far a seam's foot is from its top, as a share of the width.
inline constexpr float kLean = 0.075F;
/// How much of the way that is left goes by in one step.
inline constexpr float kResponse = 0.16F;
inline constexpr float kArrived = 0.0005F;

} // namespace

void Panels::Eased::advance() {
  at = settled() ? target : std::lerp(at, target, kResponse);
}

bool Panels::Eased::settled() const {
  return std::abs(target - at) <= kArrived;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): how many and which
Panels::Panels(std::size_t count, std::size_t chosen) : seams_(count - 1), lit_(count) {
  choose(chosen);
  for (std::vector<Eased> *values : {&seams_, &lit_}) {
    for (Eased &value : *values) {
      value.at = value.target;
    }
  }
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): a size, in its usual order
void Panels::set_size(float width, float height) {
  width_ = width;
  height_ = height;
}

float Panels::narrow_share() const {
  return (1 - kChosenShare) / static_cast<float>(seams_.size());
}

float Panels::lean() const {
  return kLean * width_;
}

void Panels::choose(std::size_t panel) {
  float seam = 0;
  for (std::size_t index = 0; index < lit_.size(); ++index) {
    lit_[index].target = index == panel ? 1.0F : 0.0F;
    seam += index == panel ? kChosenShare : narrow_share();
    if (index < seams_.size()) {
      seams_[index].target = seam;
    }
  }
}

void Panels::open(std::size_t panel) {
  choose(panel);
  for (std::size_t index = 0; index < seams_.size(); ++index) {
    // Half a seam's lean still reaches into the window from its side.
    seams_[index].target = index < panel ? -kLean : 1 + kLean;
  }
}

void Panels::advance() {
  std::ranges::for_each(seams_, &Eased::advance);
  std::ranges::for_each(lit_, &Eased::advance);
}

bool Panels::settled() const {
  return std::ranges::all_of(seams_, &Eased::settled) && std::ranges::all_of(lit_, &Eased::settled);
}

Panel Panels::panel(std::size_t index) const {
  Panel panel{.right_top = width_, .right_foot = width_};
  if (index > 0) {
    const float middle = seams_[index - 1].at * width_;
    panel.left_top = middle - (lean() / 2);
    panel.left_foot = middle + (lean() / 2);
  }
  if (index < seams_.size()) {
    const float middle = seams_[index].at * width_;
    panel.right_top = middle - (lean() / 2);
    panel.right_foot = middle + (lean() / 2);
  }
  return panel;
}

std::size_t Panels::panel_at(float x, float y) const {
  for (std::size_t index = 0; index < seams_.size(); ++index) {
    const Panel left = panel(index);
    if (x < std::lerp(left.right_top, left.right_foot, y / height_)) {
      return index;
    }
  }
  return seams_.size();
}

float Panels::widest_cover() const {
  return (kChosenShare * width_) + (count() == 2 ? lean() / 2 : lean());
}

float Panels::narrow_clear() const {
  return (narrow_share() * width_) - (count() == 2 ? lean() / 2 : lean());
}

} // namespace sparks::chooser

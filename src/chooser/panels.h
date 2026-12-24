#pragma once

#include <cstddef>
#include <vector>

namespace sparks::chooser {

/// One panel between its two seams, in pixels. A seam leans: its foot is further to the right than its top.
struct Panel {
  float left_top = 0;
  float left_foot = 0;
  float right_top = 0;
  float right_foot = 0;
};

/// Where the seams between the panels are while the choice moves. The chosen panel is the wide one.
class Panels {
public:
  explicit Panels(std::size_t count, std::size_t chosen);

  /// The window's size in pixels.
  void set_size(float width, float height);
  void choose(std::size_t panel);
  /// The chosen panel takes the whole window.
  void open(std::size_t panel);
  /// One step of a sixtieth of a second.
  void advance();
  [[nodiscard]] bool settled() const;

  [[nodiscard]] std::size_t count() const {
    return seams_.size() + 1;
  }
  [[nodiscard]] Panel panel(std::size_t index) const;
  /// 1 for a chosen panel, 0 for another, in between while that changes.
  [[nodiscard]] float lit(std::size_t index) const {
    return lit_[index].at;
  }
  [[nodiscard]] std::size_t panel_at(float x, float y) const;

  /// What a chosen panel covers, and what stays clear between the seams of one that is not chosen.
  [[nodiscard]] float widest_cover() const;
  [[nodiscard]] float narrow_clear() const;

private:
  /// A value on its way.
  struct Eased {
    float at = 0;
    float target = 0;
    void advance();
    [[nodiscard]] bool settled() const;
  };

  [[nodiscard]] float lean() const;
  [[nodiscard]] float narrow_share() const;

  float width_ = 0;
  float height_ = 0;
  /// The middles of the seams as shares of the width.
  std::vector<Eased> seams_;
  std::vector<Eased> lit_;
};

} // namespace sparks::chooser

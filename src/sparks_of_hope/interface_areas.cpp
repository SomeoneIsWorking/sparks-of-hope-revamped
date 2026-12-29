#include "interface_areas.h"

#include "build.h"

#include "switchport/cpu/arm64_code.h"

#include <main_symbols.hpp>

#include <array>
#include <atomic>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

namespace sparks::sparks_of_hope {

namespace arm64 = switchport::cpu::arm64;

namespace {

struct Size {
  float width;
  float height;

  bool operator==(const Size &) const = default;
  Size &operator*=(const Size &by) {
    width *= by.width;
    height *= by.height;
    return *this;
  }
  Size &operator/=(const Size &by) {
    width /= by.width;
    height /= by.height;
    return *this;
  }
};

/// One direction of a widget: what it takes of its parent's size, and what it adds.
struct Extent {
  float part;
  float size;
};

/// As the game's code keeps it.
struct Widget {
  std::array<std::byte, 0x20> place;
  Extent across;
  Extent down;
  Size least;
  Size most;
  /// Whether it is as large as what it contains.
  bool fits_across;
  bool fits_down;
  bool cuts;
  /// The game leaves this byte alone: its content is measured in pixels of the picture.
  bool measured_scaled;
  float turn;
  Size scale;
  std::array<std::byte, 0x28> more;
  /// Puts what it contains in a row; it measures that without any scale.
  std::uint64_t row;
  std::uint32_t below;
  std::uint32_t end;
};
static_assert(sizeof(Widget) == 0x88 && offsetof(Widget, fits_across) == 0x40 && offsetof(Widget, scale) == 0x48 &&
              offsetof(Widget, row) == 0x78 && offsetof(Widget, below) == 0x80);

/// The picture the interface is made for.
inline constexpr Size kMadeFor = {.width = 1920.0F, .height = 1080.0F};
inline constexpr Size kNoScale = {.width = 1.0F, .height = 1.0F};

/// The parts that belong to a place in the world get the whole picture to be in.
void widen(std::span<Widget> widgets, Size view) {
  for (std::size_t at = 0; at < widgets.size(); ++at) {
    Widget &widget = widgets[at];
    if (widget.scale != kNoScale) {
      at += widget.below;
      continue;
    }
    if (Size{.width = widget.across.size, .height = widget.down.size} == kMadeFor) {
      widget.across.size = view.width;
      widget.down.size = view.height;
    }
  }
}

/// Finds what the game sizes in pixels of the picture though it is scaled to it as well: `widget` and what is below it,
/// up to the rows.
void find_scaled(std::span<Widget> widgets, Size picture_scale, bool scaled_above) {
  for (std::size_t at = 0; at < widgets.size(); at += std::size_t{widgets[at].below} + 1) {
    Widget &widget = widgets[at];
    const bool scaled = scaled_above || widget.scale != kNoScale;
    widget.measured_scaled = scaled_above && widget.row == 0 && (widget.fits_across || widget.fits_down);
    if (scaled) {
      widget.least *= picture_scale;
      widget.most *= picture_scale;
    }
    if (widget.row == 0) {
      find_scaled(widgets.subspan(at + 1, widget.below), picture_scale, scaled);
    }
  }
}

} // namespace

void widen_interface_areas(switchport::Game &game) {
  const std::uint64_t program = known_program(game, kBuild).base;
  const std::uint64_t place = program + symbols::main::ui_root_lay_out;
  const std::uint64_t next = place + 2 * sizeof(std::uint32_t);
  switchport::kernel::Process &process = game.process();
  // The size of the picture may change while the program runs.
  const auto picture_scale = std::make_shared<std::atomic<Size>>(kNoScale);
  const std::uint64_t widening =
      process.expose("interface laid out", [picture_scale](const switchport::cpu::Core &core) {
        // NOLINTBEGIN(performance-no-int-to-ptr)
        auto *const first = reinterpret_cast<Widget *>(core.x(21));
        const std::span widgets(first, std::size_t{first->below} + 1);
        const Size view = *reinterpret_cast<const Size *>(core.x(2));
        // NOLINTEND(performance-no-int-to-ptr)
        Size scale = kNoScale;
        if (view.width > kMadeFor.width || view.height > kMadeFor.height) {
          scale = view;
          scale /= kMadeFor;
          widen(widgets, view);
        }
        picture_scale->store(scale, std::memory_order_relaxed);
        find_scaled(widgets, scale, false);
      });
  const std::uint64_t page = process.add_page();
  process.write_code(page,
                     std::array{
                         arm64::page_of(17, {page, widening}),
                         arm64::add_offset_of(17, widening),
                         0xD63F0220U, // blr x17
                         0xAA1703E0U, // mov x0, x23
                         0xAA1503E1U, // mov x1, x21
                         arm64::page_of(16, {page, next}),
                         arm64::add_offset_of(16, next),
                         arm64::jump(16),
                     });
  process.write_code(place, std::array{arm64::page_of(16, {place, page}), arm64::jump(16)});

  const std::uint64_t measured = program + symbols::main::ui_content_measured;
  const std::uint64_t after_measured = measured + 2 * sizeof(std::uint32_t);
  const std::uint64_t scaling_back =
      process.expose("interface content measured", [picture_scale](switchport::cpu::Core &core) {
        const auto width = std::bit_cast<float>(static_cast<std::uint32_t>(core.x(20)));
        const auto height = std::bit_cast<float>(static_cast<std::uint32_t>(core.x(21)));
        Size size = {.width = width, .height = height};
        size /= picture_scale->load(std::memory_order_relaxed);
        // NOLINTNEXTLINE(performance-no-int-to-ptr)
        const auto &widget = *reinterpret_cast<const Widget *>(core.x(19));
        core.set_x(20, std::bit_cast<std::uint32_t>(widget.fits_across ? size.width : width));
        core.set_x(21, std::bit_cast<std::uint32_t>(widget.fits_down ? size.height : height));
      });
  const std::uint64_t measured_page = process.add_page();
  process.write_code(measured_page,
                     std::array{
                         0x39410E68U, // ldrb w8, [x19, #0x43]
                         0x34000088U, // cbz w8, past the call
                         arm64::page_of(17, {measured_page + 8, scaling_back}),
                         arm64::add_offset_of(17, scaling_back),
                         0xD63F0220U, // blr x17
                         0x1E270280U, // fmov s0, w20
                         0x1E2702A1U, // fmov s1, w21
                         arm64::page_of(16, {measured_page, after_measured}),
                         arm64::add_offset_of(16, after_measured),
                         arm64::jump(16),
                     });
  process.write_code(measured, std::array{arm64::page_of(16, {measured, measured_page}), arm64::jump(16)});
}

} // namespace sparks::sparks_of_hope

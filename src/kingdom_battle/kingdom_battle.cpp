#include "kingdom_battle/kingdom_battle.h"

#include "kingdom_battle/picture_size.h"
#include "snowdrop/frame_limit.h"

#include <kingdom_battle_symbols.hpp>

namespace sparks::kingdom_battle {

namespace {

/// Has no pictures of buttons and no settings of the port yet, see docs/plans/0007-kingdom-battle.md.
class KingdomBattle final : public TitlePart {
public:
  explicit KingdomBattle(const TitleSetup &setup)
      : limit_(known_program(setup.game, kBuild).base + symbols::kingdom_battle::g_fps_option_most) {
    set_picture_size(setup.game, setup.options.picture_lines.get());
  }

  void limit_frames(float pictures_per_second) override {
    limit_.set(pictures_per_second);
  }
  void show_buttons(bool /*xbox*/, bool /*bottom_is_a*/) override {}

private:
  snowdrop::FrameLimit limit_;
};

} // namespace

std::unique_ptr<TitlePart> make_part(const TitleSetup &setup) {
  return std::make_unique<KingdomBattle>(setup);
}

} // namespace sparks::kingdom_battle

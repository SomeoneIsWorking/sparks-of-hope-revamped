#include "kingdom_battle/kingdom_battle.h"

namespace sparks::kingdom_battle {

namespace {

/// The game as it is: none of the port's options reach it yet, see docs/plans/0007-kingdom-battle.md.
class KingdomBattle final : public TitlePart {
public:
  void limit_frames(float /*pictures_per_second*/) override {}
  void show_buttons(bool /*xbox*/, bool /*bottom_is_a*/) override {}
};

} // namespace

std::unique_ptr<TitlePart> make_part(const TitleSetup & /*setup*/) {
  return std::make_unique<KingdomBattle>();
}

} // namespace sparks::kingdom_battle

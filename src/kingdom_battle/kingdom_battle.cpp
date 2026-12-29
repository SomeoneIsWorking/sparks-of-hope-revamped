#include "kingdom_battle/kingdom_battle.h"

#include "kingdom_battle/button_pictures.h"
#include "kingdom_battle/opening.h"
#include "kingdom_battle/options_page.h"
#include "kingdom_battle/picture_size.h"
#include "kingdom_battle/quit_rows.h"
#include "port_settings.h"
#include "snowdrop/button_pictures.h"
#include "snowdrop/frame_limit.h"
#include "snowdrop/graph_nodes.h"

#include <kingdom_battle_symbols.hpp>

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <memory>
#include <vector>

namespace sparks::kingdom_battle {

namespace {

class KingdomBattle final : public TitlePart {
public:
  explicit KingdomBattle(const TitleSetup &setup)
      : base_(known_program(setup.game, kBuild).base),
        page_(port_settings(setup.options, setup.game.languages(), setup.updates)), quit_(setup.quit),
        graphs_(setup.game,
                {.nodes_made = base_ + symbols::kingdom_battle::graph_nodes_made,
                 .node_shared = base_ + symbols::kingdom_battle::graph_node_shared,
                 .node_kept = base_ + symbols::kingdom_battle::graph_node_kept,
                 .string_assign = base_ + symbols::kingdom_battle::string_assign},
                changes()),
        limit_(base_ + symbols::kingdom_battle::g_fps_option_most), buttons_(setup.game, button_pictures()),
        size_(setup.game.process(),
              prepare_picture_size(setup.game, setup.options.picture_lines.get()),
              setup.options.picture_lines.get()) {}

  void limit_frames(float pictures_per_second) override {
    limit_.set(pictures_per_second);
  }
  void size_pictures(long lines) override {
    size_.set(lines);
  }
  void show_buttons(ButtonLook look, bool bottom_is_a) override {
    buttons_.show({.look = look, .bottom_is_a = bottom_is_a});
  }

  void skip_opening() override {
    opening_.skip();
  }

private:
  std::vector<snowdrop::NodeChange> changes() {
    std::vector<snowdrop::NodeChange> all = page_.changes(base_);
    std::ranges::move(opening_.changes(base_), std::back_inserter(all));
    std::ranges::move(quit_.changes(base_), std::back_inserter(all));
    return all;
  }

  std::uint64_t base_;
  OptionsPage page_;
  Opening opening_;
  QuitRows quit_;
  snowdrop::GraphNodes graphs_;
  snowdrop::FrameLimit limit_;
  snowdrop::ButtonPictures buttons_;
  snowdrop::PictureSize size_;
};

} // namespace

std::unique_ptr<TitlePart> make_part(const TitleSetup &setup) {
  return std::make_unique<KingdomBattle>(setup);
}

} // namespace sparks::kingdom_battle

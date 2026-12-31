#include "sparks_of_hope/sparks_of_hope.h"

#include "add_on_cards.h"
#include "battle_groups.h"
#include "button_pictures.h"
#include "collector_threads.h"
#include "data_pages.h"
#include "engine_workers.h"
#include "film_player.h"
#include "game_text.h"
#include "hero_walk.h"
#include "interface_areas.h"
#include "interface_loading.h"
#include "life_cycle.h"
#include "opening.h"
#include "picture_size.h"
#include "port_settings.h"
#include "quit_row.h"
#include "script_choices.h"
#include "settings_menu.h"
#include "snowdrop/frame_limit.h"
#include "snowdrop/spoken_language.h"
#include "snowdrop/upscaling.h"

#include <main_symbols.hpp>

#include <vector>

namespace sparks::sparks_of_hope {

namespace {

/// What changes in the program before anything else does.
switchport::Game &prepare(const TitleSetup &setup) {
  set_engine_workers(setup.game, setup.workers);
  repair_film_player(setup.game);
  repair_battle_groups(setup.game);
  repair_collector_threads(setup.game);
  repair_interface_loading(setup.game);
  widen_interface_areas(setup.game);
  skip_add_on_cards(setup.game);
  return setup.game;
}

class SparksOfHope final : public TitlePart {
public:
  explicit SparksOfHope(const TitleSetup &setup)
      : quit_(setup.quit), menu_(all_settings(setup)), choices_(prepare(setup), all_choices(setup.game)),
        pages_(setup.game, all_rules()), words_(setup.game, all_texts()),
        limit_(known_program(setup.game, kBuild).base + symbols::main::g_fps_option_most),
        buttons_(setup.game, button_pictures()), life_(setup.game), opening_(setup.game, life_), walk_(setup.game),
        size_(setup.game.process(), prepare_picture_size(setup.game, setup.picture_lines), setup.picture_lines),
        language_(known_program(setup.game, kBuild).base + symbols::main::g_language_module_place),
        graphics_(setup.game.graphics()) {
    graphics_.upscaling().find_scene(snowdrop::find_scene());
  }

  void limit_frames(float pictures_per_second) override {
    limit_.set(pictures_per_second);
  }
  void size_pictures(long lines) override {
    size_.set(lines);
  }
  void upscale(Upscaling upscaling) override {
    size_.set_scene(scene_part(upscaling));
    graphics_.upscaling().turn(upscaling != Upscaling::Off);
  }
  void speak(const std::string &language) override {
    language_.set(language);
  }
  void show_buttons(ShownButtons shown) override {
    buttons_.show(shown);
  }
  void skip_opening() override {
    opening_.skip();
  }
  [[nodiscard]] std::string_view stage() const override {
    return life_.stage();
  }
  bool start_file(std::uint32_t file) override {
    return life_.start_file(file);
  }

private:
  std::vector<Setting> all_settings(const TitleSetup &setup) {
    std::vector<Setting> all = port_settings(setup.options, setup.game.languages(), setup.updates, setup.files);
    all.push_back(quit_.card());
    return all;
  }
  std::vector<ScriptChoices::Enum> all_choices(const switchport::Game &game) {
    const std::uint64_t base = known_program(game, kBuild).base;
    std::vector<ScriptChoices::Enum> all = menu_.choices(base);
    all.push_back(quit_.choices(base));
    return all;
  }
  [[nodiscard]] std::vector<DataPages::Rule> all_rules() const {
    std::vector<DataPages::Rule> all = menu_.list_rules();
    all.push_back(QuitRow::list_rule());
    return all;
  }
  [[nodiscard]] GameText::Texts all_texts() const {
    GameText::Texts all = menu_.texts();
    all.merge(quit_.texts());
    return all;
  }

  QuitRow quit_;
  SettingsMenu menu_;
  ScriptChoices choices_;
  DataPages pages_;
  GameText words_;
  snowdrop::FrameLimit limit_;
  snowdrop::ButtonPictures buttons_;
  LifeCycle life_;
  Opening opening_;
  HeroWalk walk_;
  snowdrop::PictureSize size_;
  snowdrop::SpokenLanguage language_;
  switchport::nvn::Driver &graphics_;
};

} // namespace

std::unique_ptr<TitlePart> make_part(const TitleSetup &setup) {
  return std::make_unique<SparksOfHope>(setup);
}

} // namespace sparks::sparks_of_hope

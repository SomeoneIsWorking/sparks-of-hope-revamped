#include "menu_entries.h"

#include <algorithm>
#include <utility>

namespace sparks {

namespace {

template <typename Value> struct ValueChoice {
  Value value;
  SettingsMenu::Choice shown;
};

/// A card whose choices are values of one option. A value of none of them shows as the last smaller one.
template <typename Value>
SettingsMenu::Entry entry(SettingsMenu::Section section,
                          std::string title,
                          Option<Value> &option,
                          const std::vector<ValueChoice<Value>> &choices) {
  SettingsMenu::Entry made{
      .section = section, .title = std::move(title), .choices = {}, .chosen = {}, .choose = {}, .reset = {}};
  std::vector<Value> values;
  for (const ValueChoice<Value> &choice : choices) {
    made.choices.push_back(choice.shown);
    values.push_back(choice.value);
  }
  made.chosen = [&option, values] {
    const auto after = std::ranges::upper_bound(values, option.get());
    return static_cast<std::size_t>(std::max<std::ptrdiff_t>(after - values.begin() - 1, 0));
  };
  made.choose = [&option, values](std::size_t choice) {
    option.set(values.at(choice));
  };
  made.reset = [&option] {
    option.reset();
  };
  return made;
}

} // namespace

std::vector<SettingsMenu::Entry> menu_entries(PlayerOptions &options) {
  return {
      entry<bool>(SettingsMenu::Section::Interface,
                  "FULL SCREEN",
                  options.full_screen,
                  {{false, {.name = "Off", .description = "The game runs in a window."}},
                   {true, {.name = "On", .description = "The game fills the screen."}}}),
      entry<long>(SettingsMenu::Section::Interface,
                  "FRAME RATE",
                  options.frame_rate,
                  {{30, {.name = "30", .description = "30 pictures a second, as on the console."}},
                   {60, {.name = "60", .description = "60 pictures a second, for smoother movement."}}}),
      entry<long>(SettingsMenu::Section::Interface,
                  "RESOLUTION",
                  options.picture_lines,
                  {{720, {.name = "720p", .description = "Fastest. Used from the next start."}},
                   {1080, {.name = "1080p", .description = "As on the console. Used from the next start."}},
                   {1440, {.name = "1440p", .description = "Sharper. Used from the next start."}},
                   {2160, {.name = "4K", .description = "Sharpest. Used from the next start."}}}),
      entry<bool>(SettingsMenu::Section::Interface,
                  "GAME FILES",
                  options.choose_files,
                  {{false, {.name = "Keep", .description = "The port goes on with the files it has."}},
                   {true, {.name = "Choose again", .description = "The next start asks for the game's files."}}}),
      entry<long>(SettingsMenu::Section::Controls,
                  "BUTTON PICTURES",
                  options.button_style,
                  {{0, {.name = "Automatic", .description = "Those of the controller in use."}},
                   {1, {.name = "Xbox", .description = "A at the bottom, B on the right."}},
                   {2, {.name = "Switch", .description = "B at the bottom, A on the right."}}}),
      entry<bool>(SettingsMenu::Section::Controls,
                  "CONFIRM BUTTON",
                  options.bottom_confirms,
                  {{false, {.name = "Right", .description = "As on the console: right confirms, bottom goes back."}},
                   {true, {.name = "Bottom", .description = "Bottom confirms, right goes back."}}}),
  };
}

} // namespace sparks

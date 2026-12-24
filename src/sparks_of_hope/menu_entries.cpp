#include "menu_entries.h"

#include <algorithm>
#include <utility>

namespace sparks::sparks_of_hope {

namespace {

/// A choice whose words never change.
SettingsMenu::Choice said(std::string name, std::string description) {
  return {.name =
              [name = std::move(name)] {
                return name;
              },
          .description =
              [description = std::move(description)] {
                return description;
              }};
}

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
      .section = section, .title = std::move(title), .choices = {}, .chosen = {}, .choose = {}, .reset = {}, .act = {}};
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

/// The card that shows where an update is; a press to the right takes the next step.
SettingsMenu::Entry update_card(Updates &updates) {
  SettingsMenu::Entry made{.section = SettingsMenu::Section::Interface,
                           .title = "UPDATES",
                           .choices = {},
                           .chosen =
                               [&updates] {
                                 return updates.page();
                               },
                           .choose = {},
                           .reset = {},
                           .act =
                               [&updates] {
                                 updates.advance();
                               }};
  for (std::size_t page = 0; page < Updates::kPages; ++page) {
    made.choices.push_back({.name =
                                [&updates] {
                                  return updates.name();
                                },
                            .description =
                                [&updates] {
                                  return updates.description();
                                }});
  }
  return made;
}

} // namespace

std::vector<SettingsMenu::Entry> menu_entries(PlayerOptions &options, Updates *updates) {
  std::vector<SettingsMenu::Entry> entries = {
      entry<bool>(
          SettingsMenu::Section::Interface,
          "FULL SCREEN",
          options.full_screen,
          {{false, said("Off", "The game runs in a window.")}, {true, said("On", "The game fills the screen.")}}),
      entry<long>(SettingsMenu::Section::Interface,
                  "FRAME RATE",
                  options.frame_rate,
                  {{30, said("30", "30 pictures a second, as on the console.")},
                   {60, said("60", "60 pictures a second, for smoother movement.")}}),
      entry<long>(SettingsMenu::Section::Interface,
                  "RESOLUTION",
                  options.picture_lines,
                  {{720, said("720p", "Fastest. Used from the next start.")},
                   {1080, said("1080p", "As on the console. Used from the next start.")},
                   {1440, said("1440p", "Sharper. Used from the next start.")},
                   {2160, said("4K", "Sharpest. Used from the next start.")}}),
      entry<bool>(SettingsMenu::Section::Interface,
                  "GAME FILES",
                  options.choose_files,
                  {{false, said("Keep", "The port goes on with the files it has.")},
                   {true, said("Choose again", "The next start asks for the game's files.")}}),
      entry<long>(SettingsMenu::Section::Controls,
                  "BUTTON PICTURES",
                  options.button_style,
                  {{0, said("Automatic", "Those of the controller in use.")},
                   {1, said("Xbox", "A at the bottom, B on the right.")},
                   {2, said("Switch", "B at the bottom, A on the right.")}}),
      entry<bool>(SettingsMenu::Section::Controls,
                  "CONFIRM BUTTON",
                  options.bottom_confirms,
                  {{false, said("Right", "As on the console: right confirms, bottom goes back.")},
                   {true, said("Bottom", "Bottom confirms, right goes back.")}}),
  };
  if (updates != nullptr) {
    entries.push_back(update_card(*updates));
    entries.push_back(
        entry<bool>(SettingsMenu::Section::Interface,
                    "LOOK FOR UPDATES",
                    options.look_for_updates,
                    {{false, said("Off", "Only when you ask above.")},
                     {true, said("Daily", "Once a day as the game starts. Nothing is installed without you.")}}));
  }
  return entries;
}

} // namespace sparks::sparks_of_hope

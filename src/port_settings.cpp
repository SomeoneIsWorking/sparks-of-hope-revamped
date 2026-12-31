#include "port_settings.h"

#include "game_language.h"

#include <algorithm>
#include <utility>

namespace sparks {

namespace {

/// A choice whose words never change.
Setting::Choice said(std::string name, std::string description) {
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
  Setting::Choice shown;
};

/// A setting whose choices are values of one option. They stand in the order given. A value of none of them shows as
/// the largest smaller one.
template <typename Value>
Setting setting(Setting::Section section,
                std::string title,
                Option<Value> &option,
                const std::vector<ValueChoice<Value>> &choices) {
  Setting made{.section = section,
               .title = std::move(title),
               .choices = {},
               .chosen = {},
               .choose = {},
               .reset = {},
               .act = {},
               .action = {}};
  std::vector<Value> values;
  for (const ValueChoice<Value> &choice : choices) {
    made.choices.push_back(choice.shown);
    values.push_back(choice.value);
  }
  made.chosen = [&option, values] {
    std::size_t nearest = 0;
    for (std::size_t choice = 1; choice < values.size(); ++choice) {
      if (values[choice] <= option.get() && (values[nearest] > option.get() || values[nearest] < values[choice])) {
        nearest = choice;
      }
    }
    return nearest;
  };
  made.choose = [&option, values](std::size_t choice) {
    option.set(values.at(choice));
  };
  made.reset = [&option] {
    option.reset();
  };
  return made;
}

/// The setting with the languages of a game, which has `languages`.
Setting language_setting(Option<long> &option, std::span<const std::string> languages) {
  std::vector<ValueChoice<long>> choices{{kComputerLanguage, said("Automatic", "That of this computer.")}};
  for (const GameLanguage &language : kGameLanguages) {
    if (std::ranges::find(languages, language.code) != languages.end()) {
      choices.push_back({language.number, said(std::string(language.name), "Texts and subtitles.")});
    }
  }
  return setting<long>(Setting::Section::Interface, "LANGUAGE", option, choices);
}

/// A button: what stands on it, and what a press does.
Setting
button(std::string title, Setting::Choice state, std::function<void()> act, std::function<std::string()> action) {
  return {.section = Setting::Section::Interface,
          .title = std::move(title),
          .choices = {std::move(state)},
          .chosen =
              [] {
                return std::size_t{0};
              },
          .choose = {},
          .reset = {},
          .act = std::move(act),
          .action = std::move(action)};
}

/// Opens the window that asks for game files.
Setting files_setting(FilesRequest &files) {
  return button(
      "GAME FILES",
      said("Choose", "Files of the other game, or of this one again."),
      [&files] {
        files.ask();
      },
      [] {
        return std::string("Choose");
      });
}

/// Shows where an update is; a press takes the next step.
Setting update_setting(Updates &updates) {
  return button(
      "UPDATES",
      {.name =
           [&updates] {
             return updates.name();
           },
       .description =
           [&updates] {
             return updates.description();
           }},
      [&updates] {
        updates.advance();
      },
      [&updates] {
        return updates.next_step();
      });
}

} // namespace

std::vector<Setting>
port_settings(PlayerOptions &options, std::span<const std::string> languages, Updates *updates, FilesRequest *files) {
  std::vector<Setting> settings = {
      setting<bool>(
          Setting::Section::Interface,
          "FULL SCREEN",
          options.full_screen,
          {{false, said("Off", "The game runs in a window.")}, {true, said("On", "The game fills the screen.")}}),
      setting<long>(Setting::Section::Interface,
                    "FRAME RATE",
                    options.frame_rate,
                    {{30, said("30", "30 pictures a second, as on the console.")},
                     {60, said("60", "60 pictures a second, for smoother movement.")}}),
      setting<long>(Setting::Section::Interface,
                    "RESOLUTION",
                    options.picture_lines,
                    {{kWindowLines, said("Automatic", "That of the window, up to 4K.")},
                     {720, said("720p", "Fastest.")},
                     {1080, said("1080p", "As on the console.")},
                     {1440, said("1440p", "Sharper.")},
                     {2160, said("4K", "Sharpest.")}}),
      setting<long>(Setting::Section::Interface,
                    "UPSCALING",
                    options.upscaling,
                    {{0, said("Off", "Scenes are drawn at the full resolution.")},
                     {1, said("FSR Quality", "Scenes are drawn at 67% and enlarged.")},
                     {2, said("FSR Balanced", "Scenes are drawn at 59% and enlarged.")},
                     {3, said("FSR Performance", "Scenes are drawn at 50% and enlarged.")},
                     {4, said("FSR Ultra Performance", "Scenes are drawn at 33% and enlarged.")}}),
      setting<long>(Setting::Section::Controls,
                    "BUTTON PICTURES",
                    options.button_style,
                    {{0, said("Automatic", "Those of the device used last.")},
                     {1, said("Xbox", "A at the bottom, B on the right.")},
                     {4, said("PlayStation", "Cross at the bottom, circle on the right.")},
                     {2, said("Switch", "B at the bottom, A on the right.")},
                     {3, said("Keyboard", "Always the keys.")}}),
      setting<long>(Setting::Section::Controls,
                    "BUTTON ART",
                    options.button_art,
                    {{0, said("Kenney", "Flat pictures, drawn by Kenney (www.kenney.nl).")},
                     {1, said("Outlined", "Buttons with an outline.")}}),
      setting<bool>(Setting::Section::Controls,
                    "CONFIRM BUTTON",
                    options.bottom_confirms,
                    {{false, said("Right", "As on the console: right confirms, bottom goes back.")},
                     {true, said("Bottom", "Bottom confirms, right goes back.")}}),
  };
  if (!languages.empty()) {
    settings.push_back(language_setting(options.language, languages));
  }
  if (files != nullptr) {
    settings.push_back(files_setting(*files));
  }
  if (updates != nullptr) {
    settings.push_back(update_setting(*updates));
    settings.push_back(setting<bool>(Setting::Section::Interface,
                                     "LOOK FOR UPDATES",
                                     options.look_for_updates,
                                     {{false, said("Off", "Only when checked above.")},
                                      {true, said("Daily", "Once a day. Nothing is installed by itself.")}}));
  }
  return settings;
}

} // namespace sparks

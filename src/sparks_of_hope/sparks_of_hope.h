#pragma once

#include "sparks_of_hope/build.h"
#include "title.h"

namespace sparks::sparks_of_hope {

[[nodiscard]] std::unique_ptr<TitlePart> make_part(const TitleSetup &setup);

/// The key art of its menu of stories, and the name from its start.
inline constexpr snowdrop::TitleArt kArt{
    .scene = {.name = "moria/baked/mixed/ui/menu/dlcselection/ui_menu_dlc_selection_gamelogo_main.dds",
              .header = 154,
              .width = 1024,
              .height = 1024},
    .scene_part = {.x = 0, .y = 0, .width = 1024, .height = 1024},
    .focus_x = 0.54F,
    .focus_y = 0.38F,
    .wordmark = {.name = "moria/baked/mixed/ui/menu/splashscreen/"
                         "ui_menu_bootsequence_splashscreen_gamelogo_eng.dds",
                 .form = snowdrop::PictureFile::Form::Bc7Rows,
                 .header = 148,
                 .width = 1920,
                 .height = 1080}};

inline constexpr Title kTitle{.program_id = 0x0100317013770000,
                              .name = "Sparks of Hope",
                              .window_title = "Sparks of Hope: Revamped",
                              .word = "sparks-of-hope",
                              .folder = "",
                              .most_workers = 4,
                              .build = kBuild,
                              .art = kArt,
                              .make_part = make_part};

} // namespace sparks::sparks_of_hope

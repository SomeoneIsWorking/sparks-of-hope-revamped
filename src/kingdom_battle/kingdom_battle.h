#pragma once

#include "kingdom_battle/build.h"
#include "title.h"

namespace sparks::kingdom_battle {

[[nodiscard]] std::unique_ptr<TitlePart> make_part(const TitleSetup &setup);

/// A picture of the Ancient Gardens from its museum, and the name from its first menu.
inline constexpr snowdrop::TitleArt kArt{
    .scene = {.name = "moria/baked/art/ui/museum/ui_museum_artwork-04.dds", .header = 4, .width = 1024, .height = 1024},
    .scene_part = {.x = 14, .y = 244, .width = 988, .height = 534},
    .focus_x = 0.58F,
    .wordmark = {.name = "moria/baked/art/ui/intro_menu/ui_rkb_logo.dds", .width = 1024, .height = 512}};

inline constexpr Title kTitle{.program_id = 0x010067300059A000,
                              .name = "Kingdom Battle",
                              .window_title = "Mario + Rabbids Kingdom Battle",
                              .word = "kingdom-battle",
                              .folder = "kingdom-battle",
                              .most_workers = kConsoleWorkers,
                              .build = kBuild,
                              .art = kArt,
                              .make_part = make_part};

} // namespace sparks::kingdom_battle

#pragma once

#include "kingdom_battle/build.h"
#include "title.h"

namespace sparks::kingdom_battle {

[[nodiscard]] std::unique_ptr<TitlePart> make_part(const TitleSetup &setup);

inline constexpr Title kTitle{.program_id = 0x010067300059A000,
                              .name = "Kingdom Battle",
                              .window_title = "Mario + Rabbids Kingdom Battle",
                              .folder = "kingdom-battle",
                              .most_workers = kConsoleWorkers,
                              .build = kBuild,
                              .make_part = make_part};

} // namespace sparks::kingdom_battle

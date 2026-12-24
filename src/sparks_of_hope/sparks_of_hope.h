#pragma once

#include "title.h"

namespace sparks::sparks_of_hope {

[[nodiscard]] std::unique_ptr<TitlePart> make_part(const TitleSetup &setup);

inline constexpr Title kTitle{.program_id = 0x0100317013770000,
                              .name = "Sparks of Hope",
                              .window_title = "Sparks of Hope: Revamped",
                              .folder = "",
                              .most_workers = 4,
                              .free_cores = true,
                              .make_part = make_part};

} // namespace sparks::sparks_of_hope

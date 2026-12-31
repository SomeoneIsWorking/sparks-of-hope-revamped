cmake_minimum_required(VERSION 3.24)
project(sparks_of_hope VERSION 0.6.9 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Functions and lines are enough for the stack of a crash.
set(line_tables "-g1")
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  set(line_tables "-gline-tables-only")
endif()
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  string(APPEND line_tables " -gz=zstd")
endif()
foreach(language IN ITEMS C CXX ASM)
  set(CMAKE_${language}_FLAGS_RELWITHDEBINFO "-O2 ${line_tables} -DNDEBUG" CACHE STRING "" FORCE)
endforeach()

# The updater unpacks a ZIP on Windows.
if(WIN32)
  set(LUCENT_BUILD_ZIP ON CACHE BOOL "" FORCE)
endif()
set(SWITCHPORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/switchport" CACHE PATH "switchport checkout")
add_subdirectory("${SWITCHPORT_DIR}" switchport)

add_executable(sparks-of-hope
  src/main.cpp
  src/config.cpp
  src/control_channel.cpp
  src/file_judge.cpp
  src/game_choice.cpp
  src/game_files.cpp
  src/game_language.cpp
  src/game_library.cpp
  src/help.cpp
  src/known_build.cpp
  src/player_options.cpp
  src/picture_lines.cpp
  src/play_sample.cpp
  src/port_settings.cpp
  src/player_input.cpp
  src/setup_screen.cpp
  src/title.cpp
  src/updates.cpp
  src/chooser/game_chooser.cpp
  src/chooser/panels.cpp
  src/chooser/stage.cpp
  src/chooser/typeface.cpp
  src/kingdom_battle/add_on_notices.cpp
  src/kingdom_battle/button_pictures.cpp
  src/kingdom_battle/kingdom_battle.cpp
  src/kingdom_battle/opening.cpp
  src/kingdom_battle/options_page.cpp
  src/kingdom_battle/picture_size.cpp
  src/kingdom_battle/quit_rows.cpp
  src/snowdrop/button_pictures.cpp
  src/snowdrop/button_sheet.cpp
  src/snowdrop/key_pictures.cpp
  src/snowdrop/data_archive.cpp
  src/snowdrop/frame_limit.cpp
  src/snowdrop/graph_nodes.cpp
  src/snowdrop/picture_size.cpp
  src/snowdrop/spoken_language.cpp
  src/snowdrop/title_art.cpp
  src/snowdrop/upscaling.cpp
  src/sparks_of_hope/add_on_cards.cpp
  src/sparks_of_hope/battle_groups.cpp
  src/sparks_of_hope/button_pictures.cpp
  src/sparks_of_hope/collector_threads.cpp
  src/sparks_of_hope/data_pages.cpp
  src/sparks_of_hope/engine_workers.cpp
  src/sparks_of_hope/film_player.cpp
  src/sparks_of_hope/game_text.cpp
  src/sparks_of_hope/hero_walk.cpp
  src/sparks_of_hope/interface_areas.cpp
  src/sparks_of_hope/interface_loading.cpp
  src/sparks_of_hope/life_cycle.cpp
  src/sparks_of_hope/opening.cpp
  src/sparks_of_hope/picture_size.cpp
  src/sparks_of_hope/script_choices.cpp
  src/sparks_of_hope/menu_lists.cpp
  src/sparks_of_hope/quit_row.cpp
  src/sparks_of_hope/script_nodes.cpp
  src/sparks_of_hope/settings_menu.cpp
  src/sparks_of_hope/sparks_of_hope.cpp
)
target_include_directories(sparks-of-hope PRIVATE src)
target_compile_options(sparks-of-hope PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(sparks-of-hope PRIVATE switchport::switchport)

set(SELF_UPDATE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/self-update" CACHE PATH "self-update checkout")
add_subdirectory("${SELF_UPDATE_DIR}" self-update EXCLUDE_FROM_ALL)
target_link_libraries(sparks-of-hope PRIVATE self_update::self_update)
option(SPARKS_RELEASE_BUILD "A package of the project's releases, which may replace itself" OFF)
set(SPARKS_TEST_VERSION "" CACHE STRING "For the check of an update: the version this build says it is")
set(SPARKS_TEST_KEY "" CACHE STRING "For the check of an update: the only key whose signature this build takes")
# The working key and the spare one.
set(update_keys "RWS9IahuJdQqEJiAVfZfeBJ288p/2Kl+WLvYAkmyciH7UmO0+1jgGh+k\", \"RWRUMmTkVqeU/RO1kexGEzp9Y6kOMaMnF3NPM4CuSrw4d+wXVCQYAXEk")
if(SPARKS_TEST_KEY)
  set(update_keys "${SPARKS_TEST_KEY}")
endif()
set(update_version "${PROJECT_VERSION}")
if(SPARKS_TEST_VERSION)
  set(update_version "${SPARKS_TEST_VERSION}")
endif()
set_source_files_properties(src/updates.cpp PROPERTIES COMPILE_DEFINITIONS
  "SPARKS_VERSION=\"${update_version}\";SPARKS_UPDATE_KEYS=\"${update_keys}\";$<$<BOOL:${SPARKS_RELEASE_BUILD}>:SPARKS_RELEASE_BUILD>")

find_package(Freetype REQUIRED)
set(SETUP_UI_RMLUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/RmlUi" CACHE PATH "RmlUi checkout")
add_subdirectory(external/setup-ui EXCLUDE_FROM_ALL)
target_link_libraries(sparks-of-hope PRIVATE setup_ui::setup_ui Freetype::Freetype)

# What the games' own pictures are packed with.
file(GLOB zstd_sources external/zstd/lib/common/*.c external/zstd/lib/decompress/*.c)
add_library(zstd_reader STATIC ${zstd_sources})
target_compile_definitions(zstd_reader PRIVATE ZSTD_DISABLE_ASM=1)
target_include_directories(zstd_reader SYSTEM PUBLIC external/zstd/lib)
add_library(bcdec INTERFACE)
target_include_directories(bcdec SYSTEM INTERFACE external/bcdec)
target_link_libraries(sparks-of-hope PRIVATE zstd_reader bcdec)

include(external/symbol-constants/cmake/symbol_constants.cmake)
symbol_constants(sparks_symbols IMAGES "${CMAKE_CURRENT_SOURCE_DIR}/external/decomp/config/images.toml" NAMESPACE sparks::symbols)
symbol_constants(kingdom_battle_symbols IMAGES "${CMAKE_CURRENT_SOURCE_DIR}/external/kingdom-battle-decomp/config/images.toml" NAMESPACE sparks::symbols)
target_link_libraries(sparks-of-hope PRIVATE sparks_symbols kingdom_battle_symbols)

find_program(UV uv REQUIRED)
file(GLOB button_art CONFIGURE_DEPENDS
  external/port-assets/sets/devices/* external/port-assets/sets/gamepad-flat/* external/port-assets/sets/gamepad-xbox360/*
  external/port-assets/sets/gamepad-playstation/* external/port-assets/sets/controllers/* external/port-assets/sets/kenney-*/*
  external/port-assets/sets/keyboard/* external/port-assets/tools/draw_keyboard.py external/port-assets/fonts/*)
set(button_glyphs "${CMAKE_CURRENT_BINARY_DIR}/made/button_glyphs")
add_custom_command(OUTPUT "${button_glyphs}.h" "${button_glyphs}.cpp"
  COMMAND "${UV}" run --frozen --project "${CMAKE_CURRENT_SOURCE_DIR}" python "${CMAKE_CURRENT_SOURCE_DIR}/tools/draw_buttons.py" "${button_glyphs}"
  DEPENDS tools/draw_buttons.py ${button_art} uv.lock
  COMMENT "Drawing the pictures of buttons" VERBATIM)
set(setup_art "${CMAKE_CURRENT_BINARY_DIR}/made/setup_art")
add_custom_command(OUTPUT "${setup_art}.h" "${setup_art}.cpp"
  COMMAND "${UV}" run --frozen --project "${CMAKE_CURRENT_SOURCE_DIR}" python "${CMAKE_CURRENT_SOURCE_DIR}/tools/draw_setup_art.py" "${setup_art}"
  DEPENDS tools/draw_setup_art.py packaging/setup-picture.svg packaging/setup-emblem.svg uv.lock
  COMMENT "Drawing the pictures of the setup window" VERBATIM)
set(accepted_files "${CMAKE_CURRENT_BINARY_DIR}/made/accepted_files.h")
add_custom_command(OUTPUT "${accepted_files}"
  COMMAND "${UV}" run --frozen --project "${CMAKE_CURRENT_SOURCE_DIR}" python "${CMAKE_CURRENT_SOURCE_DIR}/tools/list_accepted_files.py" "${accepted_files}"
  DEPENDS tools/list_accepted_files.py recomplauncher.json README.md VERBATIM)
target_sources(sparks-of-hope PRIVATE "${accepted_files}" "${button_glyphs}.cpp" "${button_glyphs}.h" "${setup_art}.cpp" "${setup_art}.h")
target_include_directories(sparks-of-hope PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/made")

enable_testing()
add_executable(settings_menu_test tests/settings_menu_test.cpp
  src/game_language.cpp src/player_options.cpp src/port_settings.cpp src/updates.cpp
  src/sparks_of_hope/menu_lists.cpp src/sparks_of_hope/quit_row.cpp src/sparks_of_hope/script_nodes.cpp src/sparks_of_hope/settings_menu.cpp)
target_include_directories(settings_menu_test PRIVATE src)
target_compile_options(settings_menu_test PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(settings_menu_test PRIVATE switchport::switchport self_update::self_update sparks_symbols)
add_test(NAME settings_menu_test COMMAND settings_menu_test ${CMAKE_CURRENT_BINARY_DIR})

# What earlier runs of the game needed, beside the program.
file(GLOB_RECURSE needed_lists CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/data/needed" data/needed/*)
set(copy_needed_lists)
foreach(list IN LISTS needed_lists)
  cmake_path(GET list PARENT_PATH folder)
  list(APPEND copy_needed_lists
    COMMAND "${CMAKE_COMMAND}" -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/needed/${folder}"
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/data/needed/${list}" "${CMAKE_CURRENT_BINARY_DIR}/needed/${list}")
endforeach()
add_custom_target(needed_lists ALL ${copy_needed_lists} VERBATIM)

if(WIN32)
  target_platform_utf8_manifest(sparks-of-hope)
  # Every thread's stack has the size the program's file names; Linux gives 8 MB.
  target_link_options(sparks-of-hope PRIVATE -Wl,--stack,8388608)
  set_target_properties(sparks-of-hope PROPERTIES WIN32_EXECUTABLE ON)
  set(icon "${CMAKE_CURRENT_BINARY_DIR}/made/icon")
  file(GENERATE OUTPUT "${icon}.rc" CONTENT "1 ICON \"icon.ico\"\n")
  add_custom_command(OUTPUT "${icon}.ico"
    COMMAND "${UV}" run --frozen --project "${CMAKE_CURRENT_SOURCE_DIR}" python "${CMAKE_CURRENT_SOURCE_DIR}/tools/draw_icon.py" "${icon}.ico"
    DEPENDS tools/draw_icon.py packaging/icon.svg VERBATIM)
  set_source_files_properties("${icon}.rc" PROPERTIES OBJECT_DEPENDS "${icon}.ico")
  target_sources(sparks-of-hope PRIVATE "${icon}.rc")
  add_custom_command(TARGET sparks-of-hope POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_RUNTIME_DLLS:sparks-of-hope> $<TARGET_FILE_DIR:sparks-of-hope> COMMAND_EXPAND_LISTS)
endif()

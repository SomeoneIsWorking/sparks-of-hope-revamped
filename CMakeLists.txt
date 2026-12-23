cmake_minimum_required(VERSION 3.24)
project(sparks_of_hope LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SWITCHPORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/switchport" CACHE PATH "switchport checkout")
add_subdirectory("${SWITCHPORT_DIR}" switchport)

add_executable(sparks-of-hope src/main.cpp src/button_pictures.cpp src/collector_threads.cpp src/config.cpp src/data_pages.cpp src/game_text.cpp src/picture_size.cpp src/menu_entries.cpp src/player_options.cpp src/settings_menu.cpp src/control_channel.cpp src/engine_workers.cpp src/film_player.cpp src/frame_limit.cpp src/known_build.cpp src/scripted_controller.cpp)
target_compile_options(sparks-of-hope PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(sparks-of-hope PRIVATE switchport::switchport)

include(external/symbol-constants/cmake/symbol_constants.cmake)
symbol_constants(sparks_symbols IMAGES "${CMAKE_CURRENT_SOURCE_DIR}/external/decomp/config/images.toml" NAMESPACE sparks::symbols)
target_link_libraries(sparks-of-hope PRIVATE sparks_symbols)

find_program(UV uv REQUIRED)
file(GLOB button_art CONFIGURE_DEPENDS external/port-assets/sets/gamepad-flat/*)
set(button_glyphs "${CMAKE_CURRENT_BINARY_DIR}/art/button_glyphs")
add_custom_command(OUTPUT "${button_glyphs}.h" "${button_glyphs}.cpp"
  COMMAND "${UV}" run --frozen --project "${CMAKE_CURRENT_SOURCE_DIR}" python "${CMAKE_CURRENT_SOURCE_DIR}/tools/draw_buttons.py" "${button_glyphs}"
  DEPENDS tools/draw_buttons.py ${button_art} uv.lock
  COMMENT "Drawing the pictures of buttons" VERBATIM)
target_sources(sparks-of-hope PRIVATE "${button_glyphs}.cpp" "${button_glyphs}.h")
target_include_directories(sparks-of-hope PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/art")

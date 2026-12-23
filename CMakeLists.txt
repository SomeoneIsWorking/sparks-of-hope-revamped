cmake_minimum_required(VERSION 3.24)
project(sparks_of_hope LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SWITCHPORT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external/switchport" CACHE PATH "switchport checkout")
add_subdirectory("${SWITCHPORT_DIR}" switchport)

add_executable(sparks-of-hope src/main.cpp src/collector_threads.cpp src/config.cpp src/control_channel.cpp src/engine_workers.cpp src/film_player.cpp src/frame_limit.cpp src/known_build.cpp src/scripted_controller.cpp)
target_compile_options(sparks-of-hope PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(sparks-of-hope PRIVATE switchport::switchport)

include(external/symbol-constants/cmake/symbol_constants.cmake)
symbol_constants(sparks_symbols IMAGES "${CMAKE_CURRENT_SOURCE_DIR}/external/decomp/config/images.toml" NAMESPACE sparks::symbols)
target_link_libraries(sparks-of-hope PRIVATE sparks_symbols)

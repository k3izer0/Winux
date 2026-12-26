cmake_minimum_required(VERSION 3.20)

project(Winux LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(yaml-cpp CONFIG REQUIRED)

add_executable(winux
    # Orchestrator
    orchestrator/main.c
    orchestrator/wallpaper_watcher.c

    # Core
    core/retrieve_colors.c
    core/run_matugen.c
    core/wallpaper_reader.c

    # Debugging
    debugging/log.c
    debugging/init_logger.c

    # External
    external/cJSON.c

    # Writers and mutators
    writers_and_mutators/theme_writer.c
    writers_and_mutators/json_writer.c
    writers_and_mutators/flat_json_writer.c
    writers_and_mutators/ini_writer.c
    writers_and_mutators/yaml_writer.cpp
)

target_include_directories(winux PRIVATE
    core
    debugging
    external
    orchestrator
    writers_and_mutators
)

target_link_libraries(winux PRIVATE
    yaml-cpp::yaml-cpp
)

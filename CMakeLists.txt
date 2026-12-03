cmake_minimum_required(VERSION 3.22)
project(stealth_game)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

#### Setup Directories ####
set(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

#### Add External Dependencies ####
add_subdirectory("lib/SFML")
set(SFML_INCS "lib/SFML/include")

#### Box2D (physics / ray casting) ####
set(BOX2D_SAMPLES OFF CACHE BOOL "" FORCE)
set(BOX2D_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(BOX2D_BENCHMARKS OFF CACHE BOOL "" FORCE)
set(BOX2D_DOCS OFF CACHE BOOL "" FORCE)
add_subdirectory("lib/box2d")

#### Level System ####
add_library(tile_level STATIC src/tile_level_loader/level_system.cpp)
target_include_directories(tile_level INTERFACE src/tile_level_loader)
target_link_libraries(tile_level sfml-graphics)

#### Engine ####
add_library(engine STATIC
    src/engine/game_system.cpp
    src/engine/renderer.cpp
    src/engine/physics.cpp
    src/engine/ecm.cpp)
target_include_directories(engine INTERFACE src/engine)
target_link_libraries(engine sfml-graphics box2d)

#### Executable ####
add_executable(stealth_game
    src/main.cpp
    src/components.cpp
    src/scenes.cpp)
target_include_directories(stealth_game PRIVATE ${SFML_INCS} src src/tile_level_loader src/engine)
target_link_libraries(stealth_game sfml-graphics sfml-audio tile_level engine box2d)
set_target_properties(stealth_game PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:stealth_game>"
)

add_custom_command(TARGET stealth_game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PROJECT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:stealth_game>/assets"
)

if(WIN32)
    add_custom_command(TARGET stealth_game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${PROJECT_SOURCE_DIR}/lib/SFML/extlibs/bin/x64/openal32.dll"
            "$<TARGET_FILE_DIR:stealth_game>"
    )
    add_custom_command(TARGET stealth_game POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:stealth_game>
            "$<TARGET_FILE_DIR:stealth_game>"
        COMMAND_EXPAND_LISTS
    )
endif()

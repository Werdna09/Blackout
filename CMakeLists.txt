cmake_minimum_required(VERSION 3.20)
project(BLACKOUT VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(raylib 6.2.0 EXACT CONFIG REQUIRED)
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow)
endif()

add_library(blackout_core src/world/District.cpp src/ai/Navigation.cpp
    src/combat/Pistol.cpp src/core/Game.cpp src/progression/UpgradeSystem.cpp)
target_include_directories(blackout_core PUBLIC src)
add_library(blackout_view src/rendering/View.cpp src/rendering/Architecture.cpp
    src/rendering/Figures.cpp)
target_link_libraries(blackout_view PUBLIC blackout_core raylib)
add_executable(blackout src/main.cpp src/ui/Hud.cpp)
target_link_libraries(blackout PRIVATE blackout_view)

# Keep runtime assets next to the executable, also for multi-config generators.
add_custom_target(blackout_assets
    COMMAND ${CMAKE_COMMAND} -E make_directory "$<TARGET_FILE_DIR:blackout>/assets/characters"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/characters/atlas.png" "$<TARGET_FILE_DIR:blackout>/assets/characters"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets/fonts" "$<TARGET_FILE_DIR:blackout>/assets/fonts"
    VERBATIM)
add_dependencies(blackout blackout_assets)

include(CTest)
if(BUILD_TESTING)
    add_executable(core_tests tests/core_tests.cpp)
    target_link_libraries(core_tests PRIVATE blackout_core)
    foreach(scenario projection district movement navigation combat lifecycle clock
                     progression upgrades upgraded_combat)
        add_test(NAME ${scenario} COMMAND core_tests ${scenario})
    endforeach()
    option(BLACKOUT_GRAPHICS_TESTS "Run the depth-buffer regression test (requires a display)" OFF)
    if(BLACKOUT_GRAPHICS_TESTS)
        add_executable(render_depth tests/render_depth.cpp)
        target_link_libraries(render_depth PRIVATE blackout_view)
        add_test(NAME render_depth COMMAND render_depth "${CMAKE_CURRENT_SOURCE_DIR}/assets/characters/atlas.png")
    endif()
endif()

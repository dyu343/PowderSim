cmake_minimum_required(VERSION 3.15)
project(game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build only the raylib library
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(vendor/raylib)

add_executable(game)
target_sources(game 
    PRIVATE
        src/main.cpp
        src/render_util.cpp
        src/simulation_context.cpp
        src/grid.cpp
)
target_include_directories(game
    PRIVATE
        "include"
)
target_link_libraries(game 
    PRIVATE 
        raylib
)

if (MSVC)
    target_compile_options(game PRIVATE /W4)
else()
    target_compile_options(game PRIVATE -Wall -Wextra -Wpedantic)
endif()
cmake_minimum_required(VERSION 3.15)
project(game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Don't build raylib examples/games, just the library
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(vendor/raylib)

add_executable(game)
target_sources(game 
    PRIVATE
        src/main.cpp        
)
target_link_libraries(game 
    PRIVATE 
        raylib
)
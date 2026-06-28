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
)
target_include_directories(game
    PRIVATE
        "include"
)
target_link_libraries(game 
    PRIVATE 
        raylib
)

add_custom_command(TARGET game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:game>/shaders
)
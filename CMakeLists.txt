cmake_minimum_required(VERSION 3.16)

project(main)

add_executable(game)
target_sources(game 
    PRIVATE
        "src/main.cpp"    
)
target_include_directories(game
    PRIVATE
        "include"
)

# Packages
find_package(raylib CONFIG REQUIRED)

# Link to main executable target
target_link_libraries(game 
    PRIVATE 
        raylib
)
cmake_minimum_required(VERSION 3.16)

project(main)

add_executable(game)
target_sources(game 
    PRIVATE
        src/main.cpp    
)

cmake_minimum_required(VERSION 3.15)

project(Wordle LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.5.tar.gz
)

FetchContent_MakeAvailable(raylib)

add_executable(main
    main.cpp
    WordleScreen.cpp
    Wordle.cpp
)

target_link_libraries(main PRIVATE raylib)

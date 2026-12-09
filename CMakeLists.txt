cmake_minimum_required(VERSION 3.15)
project(play LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")

find_package(Threads REQUIRED)

add_executable(play
    src/main.cpp
    src/controls.cpp
    src/soundEngine.cpp
    src/miniaudio_impl.c
)

target_include_directories(play PRIVATE include third_party)

target_link_libraries(play PRIVATE Threads::Threads ${CMAKE_DL_LIBS} m)
#target_compile_definitions(play PRIVATE MUSIC_DIR="/home/joy/Music/Indie_flac/")

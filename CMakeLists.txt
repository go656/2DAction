cmake_minimum_required(VERSION 3.16)
project(sdl2_action CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)

add_executable(sdl2_action src/main.cpp)
# ソースは UTF-8。MSVC が Shift_JIS(932) と誤解して C4819 を出すのを防ぐ
if(MSVC)
    target_compile_options(sdl2_action PRIVATE /utf-8)
endif()
target_link_libraries(sdl2_action PRIVATE SDL2::SDL2)
# Windowsでは SDL2main がエントリポイントに必要
if(TARGET SDL2::SDL2main)
    target_link_libraries(sdl2_action PRIVATE SDL2::SDL2main)
endif()

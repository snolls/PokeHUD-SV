cmake_minimum_required(VERSION 3.20)
project(PokeHUD_SV_ES LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Base exlaunch para Nintendo Switch (Pokémon Púrpura / Escarlata v4.0.0)
# Compilar con devkitA64 (WSL / Docker devkitpro/devkita64 / GitHub Actions)
add_library(pokehud_core STATIC
    source/main.cpp
)

target_include_directories(pokehud_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/source
    ${CMAKE_CURRENT_SOURCE_DIR}/external/imgui
)

cmake_minimum_required(VERSION 3.20)

project(RetroGame VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# raylib directory
set(RAYLIB_ROOT "C:/Libraries/raylib" CACHE PATH "Path to raylib")

find_path(RAYLIB_INCLUDE_DIR
    raylib.h
    PATHS "${RAYLIB_ROOT}/include"
    NO_DEFAULT_PATH
    REQUIRED    
)

find_library(RAYLIB_LIBRARY
    NAMES raylib
    PATHS "${RAYLIB_ROOT}/lib"
    NO_DEFAULT_PATH
    REQUIRED
)

# import raylib library
add_library(raylib STATIC IMPORTED)

set_target_properties(raylib PROPERTIES
    IMPORTED_LOCATION "${RAYLIB_LIBRARY}"
    INTERFACE_INCLUDE_DIRECTORIES "${RAYLIB_INCLUDE_DIR}"
)

# create game executable
add_executable(RetroGame
    src/main.cpp
    src/Level.cpp
    src/LevelFactory.cpp
    src/Player.cpp
    src/Game.cpp
    src/TileProperties.cpp
    src/Item.cpp
    src/Inventory.cpp
)

target_include_directories(RetroGame PRIVATE include)

target_link_libraries(RetroGame PRIVATE
    raylib
    winmm
    gdi32
    opengl32
)
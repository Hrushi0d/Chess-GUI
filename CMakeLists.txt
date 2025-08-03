cmake_minimum_required(VERSION 3.31)
project(Chess_GUI)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add your source files
add_executable(Chess_GUI
        main.cpp
        piece.cpp
        piece.h
        pawnpiece.cpp
        pawnpiece.h
        board.cpp
        board.h
        game.cpp
        game.h
        knightpiece.cpp
        knightpiece.h
        bishoppiece.cpp
        bishoppiece.h
        queenpiece.cpp
        queenpiece.h
        rookpiece.cpp
        rookpiece.h
        kingpiece.cpp
        kingpiece.h
)

# Find raylib (assumes installed via vcpkg or system-wide)
find_package(raylib REQUIRED)

# Link raylib and required system libraries (Windows only)
target_link_libraries(Chess_GUI PRIVATE raylib)

# For Windows, you must link additional dependencies
if (WIN32)
    target_link_libraries(Chess_GUI PRIVATE winmm gdi32 opengl32)
endif()

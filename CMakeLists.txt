cmake_minimum_required(VERSION 3.16)
project(en-passant LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(chess-engine STATIC
    src/bitboard.cpp
    src/move.cpp
    src/player.cpp
    src/position.cpp
    src/opening.cpp
)

add_executable(en-passant src/main.cpp)
target_link_libraries(en-passant chess-engine)

add_executable(en-passant-uci uci/main.cpp)
target_link_libraries(en-passant-uci chess-engine)

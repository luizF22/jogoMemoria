cmake_minimum_required(VERSION 3.16)
project(memoria_game CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    main.cpp
    tabuleiro.cpp
    historico.cpp
    memoria.cpp
    ia.cpp
    jogo.cpp
)

add_executable(memoria ${SOURCES})

target_compile_options(memoria PRIVATE -Wall -Wextra -Wpedantic)

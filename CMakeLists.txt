cmake_minimum_required(VERSION 3.16)
project(oficina VERSION 1.0 LANGUAGES CXX)

# Padrao da linguagem (R3)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# O portao de avisos da Unidade I. Sera aplicado a biblioteca das classes.
set(PORTAO_DE_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

# Proximos commits:
#   add_library(oficina STATIC ...)   -> as classes (sem std::cout)
#   add_executable(demo src/main.cpp) -> a demonstracao, ligada na biblioteca

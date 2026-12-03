cmake_minimum_required(VERSION 3.16)
project(oficina VERSION 2.0 LANGUAGES CXX)

# Padrao da linguagem (R3)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# O portao de avisos da Unidade I. Sera aplicado a biblioteca das classes.
set(PORTAO_DE_AVISOS
    -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align
    -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion
    -Wformat=2 -Werror)

# As classes ficam numa biblioteca. Nenhuma delas conhece std::cout (R3).
add_library(oficina STATIC
    src/veiculo.cpp
    src/motor.cpp
    src/carro.cpp
    src/moto.cpp
    src/caminhao.cpp
    src/patio.cpp
    src/erro.cpp)

target_include_directories(oficina PUBLIC include)

# O portao incide sobre a biblioteca das classes.
target_compile_options(oficina PRIVATE ${PORTAO_DE_AVISOS})

# A demonstracao: executavel que liga na biblioteca. Quem imprime e o main.
add_executable(demo src/main.cpp)
target_link_libraries(demo PRIVATE oficina)
target_compile_options(demo PRIVATE ${PORTAO_DE_AVISOS})
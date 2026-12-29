cmake_minimum_required(VERSION 3.20)
project(JogoDasPilhas C)

set(CMAKE_C_STANDARD 11)

include_directories(.)

# Quando criar novos arquivos (tabuleiro.c, pilha.c...), adicione-os aqui.
add_executable(JogoDasPilhas
        main.c
        tabuleiro.c
        pilha.c
)

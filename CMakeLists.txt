cmake_minimum_required(VERSION 4.0)
project(Ksiazka_Telefonicza C)

set(CMAKE_C_STANDARD 11)

add_executable(Ksiazka_Telefonicza main.c
        kontakt.h
        lista.c)

cmake_minimum_required(VERSION 4.2)
project(RecorridosIterativos)

set(CMAKE_CXX_STANDARD 20)

add_executable(RecorridosIterativos main.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp
        BibliotecaCola/funcionesCola.cpp
        BibliotecaPila/funcionesPila.cpp)

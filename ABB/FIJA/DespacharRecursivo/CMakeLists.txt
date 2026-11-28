cmake_minimum_required(VERSION 4.2)
project(DespacharRecursivo)

set(CMAKE_CXX_STANDARD 20)

add_executable(DespacharRecursivo main.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp)

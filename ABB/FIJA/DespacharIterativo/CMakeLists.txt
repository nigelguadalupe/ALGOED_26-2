cmake_minimum_required(VERSION 4.2)
project(DespacharIterativo)

set(CMAKE_CXX_STANDARD 20)

add_executable(DespacharIterativo main.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp)

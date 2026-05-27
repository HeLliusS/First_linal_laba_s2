cmake_minimum_required(VERSION 4.0)
project(LinalFirstLaba)

set(CMAKE_CXX_STANDARD 20)

add_executable(LinalFirstLaba
        main.cpp
        matrix.cpp
        Gauss_method_without_main_elem.cpp
        Gauss_method_with_main_elem.cpp
        Gauss_help_functions.cpp
        lu_decompose.cpp
        matrix_generators.cpp
        experiment_helpers.cpp)

cmake_minimum_required(VERSION 3.23)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(lab)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(problem_a
    problem_a/main.cpp
)

add_executable(problem_b
    problem_b/main.cpp
)

add_executable(problem_c
    problem_c/main.cpp
)

add_executable(problem_d
    problem_d/main.cpp
)

add_executable(problem_e
    problem_e/main.cpp
)

add_executable(problem_f
    problem_f/main.cpp
)

add_executable(problem_g
    problem_g/main.cpp
)

add_executable(problem_h
    problem_h/main.cpp
)

add_executable(problem_i
    problem_i/main.cpp
)

add_executable(problem_j
    problem_j/main.cpp
    problem_j/avl.cpp
)

add_executable(problem_k
    problem_k/main.cpp
)

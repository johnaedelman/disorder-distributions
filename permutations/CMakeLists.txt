cmake_minimum_required(VERSION 4.3)
project(permutations)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(permutations PRIVATE "C:/Program Files/boost_1_92_0/boost_1_92_0")

add_executable(permutations
        main.cpp
        disorder_functions.h
        disorder_functions.cpp)


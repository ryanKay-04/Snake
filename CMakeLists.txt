cmake_minimum_required(VERSION 3.26)
project(Snake C)

set(CMAKE_C_STANDARD 11)

add_executable(Snake main.c
        map_functions.h
        map_functions.c
        snake_functions.h
        snake_functions.c)

cmake_minimum_required(VERSION 4.0)
project(lab3 C)

set(CMAKE_C_STANDARD 11)

add_executable(lab3 main.c
        headers/stack/stack.h
        src/stack/stack.c)

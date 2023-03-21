# auto-ignore build directory
file(GENERATE OUTPUT .gitignore CONTENT "*")

cmake_minimum_required(VERSION 3.20)
project(CS342_Project1 C)

set(CMAKE_C_STANDARD 11)

add_executable(CS342_Project1
        src/proctopk.c src/linkedlist.c src/linkedlist.h src/main.c src/threadtopk.c)

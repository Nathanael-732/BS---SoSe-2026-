cmake_minimum_required(VERSION 3.7.2)
project(BS___SoSe_2026_ C)

set(CMAKE_C_STANDARD 99)

add_executable(BS___SoSe_2026_
        Src/main.c
        Src/main.h
        Src/keyValStore.c
        Src/keyValStore.h
        Src/sub.c
        Src/sub.h)

find_package(Threads REQUIRED)

target_link_libraries(BS___SoSe_2026_ Threads::Threads)

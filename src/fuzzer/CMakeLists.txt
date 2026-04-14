cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 20)

set(FUZZER_SOURCES
    fuzzer.cpp
    platform.cpp
)

add_executable(melonfuzz ${FUZZER_SOURCES})
target_link_libraries(melonfuzz PRIVATE core)

cmake_minimum_required(VERSION 3.20)

project(
    TitanDBX
    VERSION 0.1.0
    DESCRIPTION "High Performance Relational Database Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TITANDBX_BUILD_TESTS "Build TitanDB X unit tests" ON)

if(TITANDBX_BUILD_TESTS)
    enable_testing()
endif()

add_subdirectory(libs)

add_executable(
    TitanDBX
    engine/src/main.cpp
)

target_link_libraries(
    TitanDBX
    PRIVATE
        titancore
        titanstorage
)
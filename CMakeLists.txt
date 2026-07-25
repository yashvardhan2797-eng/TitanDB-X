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

add_executable(
    TitanDBX
    engine/src/main.cpp
    libs/TitanCore/src/version.cpp
)

target_include_directories(
    TitanDBX
    PRIVATE
        libs/TitanCore/include
)
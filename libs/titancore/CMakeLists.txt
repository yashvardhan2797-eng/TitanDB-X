add_library(
    titancore
    STATIC
    src/error.cpp
    src/error_format.cpp
    src/logger.cpp
    src/version.cpp
)

target_include_directories(
    titancore
    PUBLIC
        include
)

target_compile_features(
    titancore
    PUBLIC
        cxx_std_23
)

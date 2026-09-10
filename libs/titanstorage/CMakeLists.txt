add_library(
    titanstorage
    STATIC
    src/disk_manager.cpp
)

target_include_directories(
    titanstorage
    PUBLIC
        include
)

target_link_libraries(
    titanstorage
    PUBLIC
        titancore
)

target_compile_features(
    titanstorage
    PUBLIC
        cxx_std_23
)

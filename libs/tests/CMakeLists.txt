include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

# Skip install rules; we only need the gtest targets.
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

add_executable(
    titan_tests
    test_error.cpp
    test_logger.cpp
    test_result.cpp
    test_version.cpp
    test_disk_manager.cpp
)

target_link_libraries(
    titan_tests
    PRIVATE
        titancore
        titanstorage
        GTest::gtest_main
)

target_compile_features(
    titan_tests
    PRIVATE
        cxx_std_23
)

include(GoogleTest)
gtest_discover_tests(titan_tests)

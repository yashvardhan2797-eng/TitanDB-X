add_subdirectory(titancore)
add_subdirectory(titanstorage)

if(TITANDBX_BUILD_TESTS)
    add_subdirectory(tests)
endif()


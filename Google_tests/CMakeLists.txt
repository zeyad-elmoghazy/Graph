project(Google_tests)

# Build the bundled GoogleTest sources so the gtest / gtest_main targets exist.
add_subdirectory(lib)

add_executable(Google_Tests_run Testcases.cpp)

# Link the library and GoogleTest targets built via add_subdirectory
target_link_libraries(Google_Tests_run
        PRIVATE
        Code_library
        gtest
        gtest_main
)

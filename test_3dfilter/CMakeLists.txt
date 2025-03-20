cmake_minimum_required(VERSION 3.10)

# Add the test executable
add_executable(filter3d_tests
    test_filter3d.cpp
    ../src/filter3d.cpp
    ../src/stb_impl.cpp
    ../src/volume.cpp
)

# Include the parent directory to access the source files
target_include_directories(filter3d_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(filter3d_tests PRIVATE ../src)


# Register with CTest
add_test(NAME FilterTests COMMAND filter3d_tests)
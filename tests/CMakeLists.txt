cmake_minimum_required(VERSION 3.10)

# Add the test executable
add_executable(image_tests
    test_image.cpp
    ../src/image.cpp
    ../src/stb_image.cpp
)

# Include the parent directory to access the source files
target_include_directories(image_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(image_tests PRIVATE ../src)
# Register with CTest
add_test(NAME ImageTests COMMAND image_tests)
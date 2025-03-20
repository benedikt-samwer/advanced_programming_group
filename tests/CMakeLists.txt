cmake_minimum_required(VERSION 3.10)

# Image tests
add_executable(image_tests
    test_image.cpp
    ../src/image.cpp
    ../src/stb_image.cpp
)
target_include_directories(image_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ../src)
add_test(NAME ImageTests COMMAND image_tests)

# Filter tests
add_executable(filter_tests
    test_filter.cpp
    ../src/image.cpp
    ../src/filter.cpp
    ../src/stb_image.cpp
)
target_include_directories(filter_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ../src)
add_test(NAME FilterTests COMMAND filter_tests)

# Filter 3D tests
add_executable(filter3d_tests
    test_filter3d.cpp
    ../src/filter3d.cpp
    ../src/volume.cpp      
    ../src/slice.cpp         
    ../src/image.cpp       
    ../src/stb_image.cpp     
)
target_include_directories(filter3d_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ../src)
add_test(NAME Filter3DTests COMMAND filter3d_tests)  # <-- Must match the target name


# Projection and Slicing Tests
add_executable(projection_tests
    test_3dProjectionSlicing.cpp
    ../src/projection.cpp
    ../src/volume.cpp      
    ../src/slice.cpp         
    ../src/image.cpp       
    ../src/stb_image.cpp     
)
target_include_directories(projection_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ../src)
add_test(NAME ProjectionTests COMMAND projection_tests)  # <-- Must match the target name
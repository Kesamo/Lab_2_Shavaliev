cmake_minimum_required(VERSION 3.16)

project(Lab_2_Shavaliev LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(LAB1_INCLUDE_DIR
    ${CMAKE_CURRENT_SOURCE_DIR}/external/Lab_1_Shavaliev/include
)

add_library(lab2_headers INTERFACE)

target_compile_features(lab2_headers INTERFACE cxx_std_20)

target_include_directories(lab2_headers INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${LAB1_INCLUDE_DIR}
    ${LAB1_INCLUDE_DIR}/Lab_2_2026/src/sequences/SequenceArray
    ${LAB1_INCLUDE_DIR}/Lab_2_2026/src/sequences
    ${LAB1_INCLUDE_DIR}/Lab_2_2026/src/core
    ${LAB1_INCLUDE_DIR}/Lab_2_2026/src/utils
)

add_executable(lab2
    src/main.cpp
    gui/PlayWidget.cpp
)

target_link_libraries(lab2 PRIVATE
    lab2_headers
    Qt6::Widgets
)

target_include_directories(lab2 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
)

add_executable(lab2_benchmarks
    benchmarks/MoveSearch_benchmark.cpp
)
target_link_libraries(lab2_benchmarks PRIVATE lab2_headers)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(external/googletest)

    add_executable(lab2_tests
        test/Board_test.cpp
        test/Game_test.cpp
        test/AvlFind_test.cpp
        test/MoveSearch_test.cpp
        test/PlayWidget_test.cpp
        gui/PlayWidget.cpp
    )

    target_link_libraries(lab2_tests PRIVATE
        lab2_headers
        GTest::gtest_main
        Qt6::Widgets
    )

    target_include_directories(lab2_tests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/gui
    )

    include(GoogleTest)
    gtest_discover_tests(lab2_tests)
endif()

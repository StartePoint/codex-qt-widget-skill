cmake_minimum_required(VERSION 3.16)

project({{TEST_TARGET}} LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 5.14.2 REQUIRED COMPONENTS Core Test Widgets)

add_executable({{TEST_TARGET}}
    tst_widget_feature.cpp
    {{SRC_UNDER_TEST}}
    {{HEADER_UNDER_TEST}}
)

target_link_libraries({{TEST_TARGET}} PRIVATE
    Qt5::Core
    Qt5::Test
    Qt5::Widgets
)

add_test(NAME {{TEST_TARGET}} COMMAND {{TEST_TARGET}})

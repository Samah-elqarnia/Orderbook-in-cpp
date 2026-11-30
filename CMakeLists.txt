cmake_minimum_required(VERSION 3.16)

project(OrderbookGUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(OrderbookGUI
    gui/main.cpp
    gui/MainWindow.cpp
    gui/MainWindow.h
    core/Orderbook.cpp
)

set_target_properties(OrderbookGUI PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_BUNDLE_NAME "OrderbookGUI"
)

target_include_directories(OrderbookGUI PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/core
)
target_link_libraries(OrderbookGUI PRIVATE Qt6::Widgets)

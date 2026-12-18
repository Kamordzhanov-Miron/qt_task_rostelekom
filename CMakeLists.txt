cmake_minimum_required(VERSION 3.16)
project(RostelTask LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Sql)

add_executable(RostelTask
    src/main.cpp
    src/database/databasemanager.cpp
    src/graphics/basefigureitem.cpp
    src/graphics/rectitem.cpp
    src/graphics/ellipseitem.cpp
    src/graphics/polygonitem.cpp
    src/graphics/connectionitem.cpp
    src/graphics/figurecountdelegate.cpp
    src/ui/mainwindow.cpp
)

target_include_directories(RostelTask PRIVATE src)
target_link_libraries(RostelTask PRIVATE Qt6::Widgets Qt6::Sql)
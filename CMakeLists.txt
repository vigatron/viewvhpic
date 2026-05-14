cmake_minimum_required(VERSION 3.5)
project(appviewvhpic CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

find_package(Qt5 REQUIRED Core Widgets Gui)

include_directories(mods)


file( GLOB_RECURSE source_list_mods
    appviewvhpic.cpp
    mods/*
)

add_executable(appviewvhpic ${source_list_mods} )

target_link_libraries(appviewvhpic Qt5::Core Qt5::Widgets Qt5::Gui)

add_custom_command(TARGET appviewvhpic POST_BUILD
    COMMAND cp "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}" "$ENV{HOME}/bin/${CMAKE_PROJECT_NAME}"
)

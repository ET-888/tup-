cmake_minimum_required(VERSION 3.16)
project(Cube_Recognition)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(Cube_Recognition ./Cube_Recognition.cpp)

target_link_libraries(Cube_Recognition ${OpenCV_LIBS})

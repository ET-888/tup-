cmake_minimum_required(VERSION 3.16)
project(ball_capture)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ball_capture ./ball_capture.cpp)

target_link_libraries(ball_capture ${OpenCV_LIBS})
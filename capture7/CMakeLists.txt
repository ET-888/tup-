cmake_minimum_required(VERSION 3.16)
project(ball_capture5)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ball_capture5 ./ball_capture5.cpp)

target_link_libraries(ball_capture5 ${OpenCV_LIBS})

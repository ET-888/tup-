cmake_minimum_required(VERSION 3.16)
project(ball_capture2)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ball_capture2 ./ball_capture2.cpp)

target_link_libraries(ball_capture2 ${OpenCV_LIBS})
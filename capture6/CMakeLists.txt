cmake_minimum_required(VERSION 3.16)
project(ball_capture4)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ball_capture4 ./ball_capture4.cpp)

target_link_libraries(ball_capture4 ${OpenCV_LIBS})

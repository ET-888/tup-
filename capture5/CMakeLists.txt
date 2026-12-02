cmake_minimum_required(VERSION 3.16)
project(ball_capture3)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ball_capture3 ./ball_capture3.cpp)

target_link_libraries(ball_capture3 ${OpenCV_LIBS})

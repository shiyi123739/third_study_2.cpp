cmake_minimum_required(VERSION 3.10)
project(ImageProcessingTasks)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(task1_grayscale src/task1_grayscale.cpp)
add_executable(task2_black_background src/task2_black_background.cpp)
add_executable(task3_single_channel src/task3_single_channel.cpp)
add_executable(task4_text_detection src/task4_text_detection.cpp)
add_executable(task5_rotate src/task5_rotate.cpp)

target_link_libraries(task1_grayscale ${OpenCV_LIBS})
target_link_libraries(task2_black_background ${OpenCV_LIBS})
target_link_libraries(task3_single_channel ${OpenCV_LIBS})
target_link_libraries(task4_text_detection ${OpenCV_LIBS})
target_link_libraries(task5_rotate ${OpenCV_LIBS})

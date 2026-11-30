cmake_minimum_required(VERSION 3.10)

project(robot_data_algorithms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(advio_imu_check
    src/01_monotonicity_check/advio_imu_check.cpp
    src/01_monotonicity_check/monotonicity_check.cpp
)

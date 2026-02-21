cmake_minimum_required(VERSION 3.16)
project(vslam_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
find_package(Eigen3 REQUIRED)
find_package(yaml-cpp REQUIRED)

add_executable(run_kitti 
    apps/run_kitti.cpp
    core/io/kitti_loader.cpp)

target_include_directories(run_kitti PRIVATE ${CMAKE_SOURCE_DIR})
target_link_libraries(run_kitti PRIVATE ${OpenCV_LIBS} Eigen3::Eigen yaml-cpp)

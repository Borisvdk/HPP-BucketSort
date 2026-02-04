cmake_minimum_required(VERSION 3.16)

project(BucketSort LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bucket_sort src/bucket_sort.cpp)
target_include_directories(bucket_sort PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(bucket_sort_main src/main.cpp)
target_link_libraries(bucket_sort_main PRIVATE bucket_sort)

add_executable(bucket_sort_benchmark benchmark/benchmark.cpp)
target_link_libraries(bucket_sort_benchmark PRIVATE bucket_sort)

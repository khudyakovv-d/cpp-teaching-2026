cmake_minimum_required(VERSION 3.20)
project(templates_demo LANGUAGES CXX)

add_executable(templates_demo main.cpp)
target_compile_features(templates_demo PRIVATE cxx_std_20)

add_executable(templates_arrays_demo EXCLUDE_FROM_ALL array_examples.cpp)
target_compile_features(templates_arrays_demo PRIVATE cxx_std_20)

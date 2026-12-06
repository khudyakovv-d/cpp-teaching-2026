cmake_minimum_required(VERSION 3.20)
project(oop_principles_examples LANGUAGES CXX)

add_executable(abstraction_demo abstraction.cpp)
add_executable(encapsulation_demo encapsulation.cpp)
add_executable(modularity_demo modularity/main.cpp modularity/delivery.cpp)
add_executable(hierarchy_demo hierarchy.cpp)
add_executable(typing_demo typing.cpp)
add_executable(concurrency_demo concurrency.cpp)
add_executable(persistence_demo persistence.cpp)

foreach(example abstraction encapsulation modularity hierarchy typing concurrency persistence)
    target_compile_features(${example}_demo PRIVATE cxx_std_20)
endforeach()

find_package(Threads REQUIRED)
target_link_libraries(concurrency_demo PRIVATE Threads::Threads)

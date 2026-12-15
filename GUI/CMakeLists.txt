cmake_minimum_required(VERSION 3.16)
project(NetworkDefenseQt LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(NetworkDefenseQt main.cpp)
target_compile_features(NetworkDefenseQt PRIVATE cxx_std_17)
target_link_libraries(NetworkDefenseQt PRIVATE Qt6::Widgets)

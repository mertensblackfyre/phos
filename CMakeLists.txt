cmake_minimum_required(VERSION 3.16)
project(phos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(fmt REQUIRED)
find_package(GTest REQUIRED)
find_package(logalter CONFIG REQUIRED)


add_executable(phos src/main.cc)

target_link_libraries(phos PRIVATE Qt6::Widgets fmt::fmt logalter::logalter)

cmake_minimum_required(VERSION 3.16)
project(phos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
option(ENABLE_ASAN "Enable AddressSanitizer" ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(fmt REQUIRED)
find_package(GTest REQUIRED)
find_package(logalter CONFIG REQUIRED)

set(CMAKE_AUTORCC ON)
add_executable(phos src/main.cc include/ui/file_tree.h assets/assets.qrc)

target_include_directories(phos PRIVATE include)
target_link_libraries(phos PRIVATE Qt6::Widgets fmt::fmt logalter::logalter)
target_compile_options(phos PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -fsanitize=address
    -fno-omit-frame-pointer
    -g
)
target_link_options(phos PRIVATE
      -fsanitize=address
  )

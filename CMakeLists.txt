cmake_minimum_required(VERSION 3.10)

project(MicroVectorEditor CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

# For enabling warnings
# add_compile_options(-Wall -Wextra -Wpedantic)

add_executable(micro_vector_editor main.cc)

target_link_libraries(micro_vector_editor
  PRIVATE
    Qt5::Widgets
    gui
    model
    core
)

add_subdirectory(core)
add_subdirectory(model)
add_subdirectory(gui)


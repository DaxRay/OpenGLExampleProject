cmake_minimum_required(VERSION 3.20)
project(NanofortProject LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(external/glfw-3.4)
add_library(glad STATIC external/glad/src/gl.c)
target_include_directories(glad PUBLIC external/glad/include)
add_subdirectory(NanofortProject)
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT NanofortProject)

target_link_libraries(NanofortProject PRIVATE glfw)

target_link_libraries(NanofortProject PRIVATE glfw glad)

target_compile_definitions(NanofortProject PRIVATE GLFW_INCLUDE_NONE)

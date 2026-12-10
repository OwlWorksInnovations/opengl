cmake_minimum_required(VERSION 3.20)

project(OpenGL LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(glad STATIC "C:/CPP_INCLUDE/glad/src/glad.c")
target_include_directories(glad PUBLIC "C:/CPP_INCLUDE/glad/include")

add_subdirectory("C:/CPP_INCLUDE/glfw-3.5.1" "${CMAKE_BINARY_DIR}/glfw_build")
add_subdirectory("C:/CPP_INCLUDE/glm" "${CMAKE_BINARY_DIR}/glm_build")

add_executable(opengl src/main.cpp)

target_include_directories(opengl PRIVATE "C:/CPP_INCLUDE/stb")

target_link_libraries(opengl PRIVATE glad glfw glm ${CMAKE_DL_LIBS})
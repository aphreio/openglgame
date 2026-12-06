cmake_minimum_required(VERSION 4.4.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_COMPILER clang)

project("OpenGL Game")

add_subdirectory(third_party/glfw-3.5.1)
add_subdirectory(third_party/glad)

find_package(OpenGL REQUIRED)

file(GLOB SOURCES "src/*.cpp")
file(COPY ${CMAKE_SOURCE_DIR}/ResourceFiles/Shaders
DESTINATION ${CMAKE_BINARY_DIR})

add_executable(OpenGL_Game
${SOURCES}
${CMAKE_SOURCE_DIR}/third_party/glad/src/gl.c
)
target_compile_definitions(OpenGL_Game
PRIVATE SHADER_DIR="${CMAKE_SOURCE_DIR}/ResourceFiles/Shaders/")

target_include_directories(OpenGL_Game PRIVATE
    ${CMAKE_SOURCE_DIR}/third_party/glad/include
)

target_link_libraries(OpenGL_Game
    PRIVATE
        glad
        glfw
        OpenGL::GL
)

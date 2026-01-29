cmake_minimum_required(VERSION 3.17)
math(EXPR STACK_SIZE "16 * 1024 * 1024")
project(tri)

add_executable(TriProject glad.c main.cpp shaders.cpp textures.cpp)

target_link_libraries(TriProject  GL dl glfw)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,-z,stack-size=1000000")

add_custom_target(
    run 
    COMMAND $<TARGET_FILE:TriProject>
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Running the project executable..."

    DEPENDS TriProject
)

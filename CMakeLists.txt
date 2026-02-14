cmake_minimum_required(VERSION 3.21)

project(ShaderWizard)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EXT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")
set(GLAD_SOURCE "${EXT_DIR}/glad/src/glad.c")

add_subdirectory("${EXT_DIR}/glfw")
add_subdirectory("${EXT_DIR}/glm")
add_subdirectory("${EXT_DIR}/nfd")

add_executable(ShaderWizard "src/main.cpp" "src/shader.cpp" ${GLAD_SOURCE})

target_include_directories(ShaderWizard PRIVATE "${EXT_DIR}/glad/include")
target_compile_definitions(ShaderWizard PRIVATE SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders/")

target_link_libraries(ShaderWizard PRIVATE
    glfw
    glm::glm
    nfd
)
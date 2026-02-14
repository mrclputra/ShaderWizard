cmake_minimum_required(VERSION 3.21)

project(ShaderWizard)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(EXT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/external")
set(GLAD_SOURCE "${EXT_DIR}/glad/src/glad.c")

set(FFMPEG_DIR "${EXT_DIR}/ffmpeg")
set(FFMPEG_INCLUDE_DIR "${FFMPEG_DIR}/include")
set(FFMPEG_LIB_DIR "${FFMPEG_DIR}/lib")

add_subdirectory("${EXT_DIR}/glfw")
add_subdirectory("${EXT_DIR}/glm")

add_executable(ShaderWizard "src/main.cpp" ${GLAD_SOURCE})

target_include_directories(ShaderWizard PRIVATE
    "${EXT_DIR}/glad/include"
    "${FFMPEG_INCLUDE_DIR}"
)

target_link_directories(ShaderWizard PRIVATE "${FFMPEG_LIB_DIR}")

target_link_libraries(ShaderWizard PRIVATE
    glfw
    glm::glm
    avcodec
    avformat
    avutil
    swscale
)
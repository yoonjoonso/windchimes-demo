cmake_minimum_required(VERSION 3.24)
project(windchimes-demo)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(windchimes-demo src/main.cpp src/engine/shader.cpp 
    src/engine/mesh.cpp src/engine/window.cpp src/engine/controls.cpp
    src/chimes/chimePart.cpp src/chimes/rod.cpp src/chimes/holder.cpp src/chimes/wire.cpp src/chimes/chime.cpp
    src/physics/collision.cpp)

include(FetchContent)
FetchContent_Declare(glfw GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.4)
FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.1)
FetchContent_MakeAvailable(glfw glm)

add_library(glad external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

add_library(miniaudio external/miniaudio/miniaudio.c)
target_include_directories(miniaudio PUBLIC external/miniaudio)

target_include_directories(windchimes-demo PRIVATE src)
target_link_libraries(windchimes-demo PRIVATE glfw glad glm miniaudio)
target_compile_definitions(windchimes-demo PRIVATE
    SHADER_DIR="shaders/"
    AUDIO_DIR="audio/")

add_custom_command(TARGET windchimes-demo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/shaders $<TARGET_FILE_DIR:windchimes-demo>/shaders
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/audio $<TARGET_FILE_DIR:windchimes-demo>/audio)
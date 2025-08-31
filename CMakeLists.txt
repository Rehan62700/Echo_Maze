cmake_minimum_required(VERSION 3.16)
project(EchoMaze LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Define where external libs are located
set(EXTERNAL_DIR "${CMAKE_SOURCE_DIR}/external")

# Add glfw - assume it has its own CMakeLists or compiled library
add_subdirectory(${EXTERNAL_DIR}/glfw)

# Glad (single-file C)
add_library(glad STATIC ${EXTERNAL_DIR}/glad/src/glad.c)
target_include_directories(glad PUBLIC ${EXTERNAL_DIR}/glad/include)
set_target_properties(glad PROPERTIES LINKER_LANGUAGE C)

# ImGui - compile core + backends (glfw + opengl3)
file(GLOB IMGUI_SRC
  ${EXTERNAL_DIR}/imgui/*.cpp
  ${EXTERNAL_DIR}/imgui/backends/imgui_impl_glfw.cpp
  ${EXTERNAL_DIR}/imgui/backends/imgui_impl_opengl3.cpp
)
add_library(imgui STATIC ${IMGUI_SRC})
target_include_directories(imgui PUBLIC ${EXTERNAL_DIR}/imgui ${EXTERNAL_DIR}/imgui/backends)
target_link_libraries(imgui PUBLIC glfw glad)

# stb (header-only, just make sure include path exists)
include_directories(${EXTERNAL_DIR}/stb)

# Project sources
file(GLOB_RECURSE SRC
  src/*.cpp src/*/*.cpp
  src/*/*/*.cpp
)

add_executable(EchoMaze ${SRC})

target_include_directories(EchoMaze PRIVATE src ${EXTERNAL_DIR}/glad/include ${EXTERNAL_DIR}/imgui ${EXTERNAL_DIR}/imgui/backends ${EXTERNAL_DIR}/stb ${EXTERNAL_DIR}/glm ${EXTERNAL_DIR}/glfw/include)
target_link_libraries(EchoMaze PRIVATE glfw glad imgui)

if (UNIX)
  find_package(OpenGL REQUIRED)
  target_link_libraries(EchoMaze PRIVATE OpenGL::GL)
endif()

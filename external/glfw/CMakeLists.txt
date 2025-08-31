cmake_minimum_required(VERSION 3.16)

add_library(glfw STATIC
    src/glfw_stub.cpp
)

target_include_directories(glfw PUBLIC include)

# Set target properties
set_target_properties(glfw PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)
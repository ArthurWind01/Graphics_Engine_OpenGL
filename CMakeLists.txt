cmake_minimum_required(VERSION 4.1)
project(Graphics_Engine_OpenGL)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optional: Enable warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()


add_subdirectory(external/glfw-3.4)

add_library(glad STATIC
        external/glad/src/glad.c
)

target_include_directories(glad
        PUBLIC
        external/glad/include
)

add_executable(Graphics_Engine_OpenGL src/main.cpp)

target_include_directories(Graphics_Engine_OpenGL
        PRIVATE
        external/glad/include
        external/glfw-3.4/include
)

target_link_libraries(Graphics_Engine_OpenGL
        PRIVATE
        glfw
        glad
)

target_link_libraries(Graphics_Engine_OpenGL
        PRIVATE
        glfw
        glad
)

if (WIN32)
    target_compile_definitions(Graphics_Engine_OpenGL PRIVATE PLATFORM_WINDOWS)
endif()

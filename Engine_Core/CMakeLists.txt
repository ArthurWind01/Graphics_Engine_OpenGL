cmake_minimum_required(VERSION 4.1 FATAL_ERROR)

project(Engine_Core)


add_library(${PROJECT_NAME}
        includes/EngineCore/Application.h
        src/EngineCore/Application.cpp
        includes/EngineCore/Window.h
        src/EngineCore/Window.cpp
        includes/EngineCore/Event.h
        src/EngineCore/Render/OpenGL/ShaderProgram.cpp
        src/EngineCore/Render/OpenGL/ShaderProgram.h
        src/EngineCore/Render/OpenGL/VertexBuffer.cpp
        src/EngineCore/Render/OpenGL/VertexBuffer.h
        src/EngineCore/Render/OpenGL/VertexArray.cpp
        src/EngineCore/Render/OpenGL/VertexArray.h
)

target_include_directories(${PROJECT_NAME} PUBLIC includes)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)


add_subdirectory(../external/glfw-3.4 ${CMAKE_BINARY_DIR}/glfw)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

add_subdirectory(../external/glad {CMAKE_BINARY_DIR}/glad)
target_link_libraries(${PROJECT_NAME} PRIVATE glad)

add_subdirectory(../external/spdlog-1.x ${CMAKE_BINARY_DIR}/spdlog)
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog)
cmake_minimum_required(VERSION 4.1 FATAL_ERROR)

project(Engine_Core)

set(ENGINE_PUBLIC_INCLUDES
        includes/EngineCore/Application.h
        includes/EngineCore/Log.hpp
        includes/EngineCore/Event.h
        includes/EngineCore/Camera.h
)

set(ENGINE_PRIVATE_INCLUDES
        includes/EngineCore/Window.h
        src/EngineCore/Rendering/OpenGL/Render_Components/ShaderProgram.h
        src/EngineCore/Rendering/OpenGL/Render_Components/VertexBuffer.h
        src/EngineCore/Rendering/OpenGL/Render_Components/VertexArray.h
        src/EngineCore/Rendering/OpenGL/Render_Components/IndexBuffer.h
        src/EngineCore/Rendering/OpenGL/Render_Components/Texture2D.h
        src/EngineCore/Rendering/OpenGL/Renderer_OpenGL.h
        src/EngineCore/Modules/UIModule.h
        includes/EngineCore/Keys.h
        includes/EngineCore/Input.h
)

set(ENGINE_PRIVATE_SOURCES
        src/EngineCore/Application.cpp
        src/EngineCore/Window.cpp
        src/EngineCore/Camera.cpp
        src/EngineCore/Rendering/OpenGL/Render_Components/ShaderProgram.cpp
        src/EngineCore/Rendering/OpenGL/Render_Components/VertexBuffer.cpp
        src/EngineCore/Rendering/OpenGL/Render_Components/VertexArray.cpp
        src/EngineCore/Rendering/OpenGL/Render_Components/IndexBuffer.cpp
        src/EngineCore/Rendering/OpenGL/Renderer_OpenGL.cpp
        src/EngineCore/Modules/UIModule.cpp
        src/EngineCore/Input.cpp
        src/EngineCore/Rendering/OpenGL/Render_Components/Texture2D.cpp
)

set(ENGINE_ALL_SOURCES
        ${ENGINE_PUBLIC_INCLUDES}
        ${ENGINE_PRIVATE_INCLUDES}
        ${ENGINE_PRIVATE_SOURCES}
)

add_library(${PROJECT_NAME} STATIC
        ${ENGINE_ALL_SOURCES}
)

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES
        ${ENGINE_ALL_SOURCES}
)

target_include_directories(${PROJECT_NAME} PUBLIC includes)
target_include_directories(${PROJECT_NAME} PRIVATE src)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)


add_subdirectory(../external/glfw-3.4 ${CMAKE_BINARY_DIR}/glfw)
target_link_libraries(${PROJECT_NAME} PRIVATE glfw)

add_subdirectory(../external/glad {CMAKE_BINARY_DIR}/glad)
target_link_libraries(${PROJECT_NAME} PRIVATE glad)


target_link_libraries(${PROJECT_NAME} PRIVATE ImGui)

add_subdirectory(../external/spdlog-1.x ${CMAKE_BINARY_DIR}/spdlog)
target_link_libraries(${PROJECT_NAME} PRIVATE spdlog)

add_subdirectory(../external/glm ${CMAKE_BINARY_DIR}/glm)
target_link_libraries(${PROJECT_NAME} PRIVATE glm)

set(IMGUI_INCLUDES
        ../external/imgui/imgui.h
        ../external/imgui/backends/imgui_impl_glfw.h
        ../external/imgui/backends/imgui_impl_opengl3.h
)

set(IMGUI_SOURCES
        ../external/imgui/imgui.cpp
        ../external/imgui/backends/imgui_impl_glfw.cpp
        ../external/imgui/backends/imgui_impl_opengl3.cpp
        ../external/imgui/imgui_demo.cpp
        ../external/imgui/imgui_tables.cpp
        ../external/imgui/imgui_widgets.cpp
        ../external/imgui/imgui_draw.cpp
)

add_library(ImGui STATIC
        ${IMGUI_INCLUDES}
        ${IMGUI_SOURCES}
)

target_include_directories(ImGui PUBLIC ../external)
target_include_directories(ImGui PUBLIC ../external/imgui)
target_link_libraries(ImGui PRIVATE glad glfw)


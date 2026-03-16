cmake_minimum_required(VERSION 4.1)

project(Engine_Editor)

add_executable(${PROJECT_NAME}
        src/main.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE Engine_Core ImGui glm)
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)

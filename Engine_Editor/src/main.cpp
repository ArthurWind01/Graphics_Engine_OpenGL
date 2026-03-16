#include <iostream>
#include <memory>
#include <imgui/imgui.h>

#include <EngineCore/Application.h>

#include "EngineCore/Input.h"

class EngineEditor : public GraphicsEngine::Application
{
    void on_update() override
    {
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_W))
        {
            camera_position[2] -= 0.01f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_S))
        {
            camera_position[2] += 0.01f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_A))
        {
            camera_position[0] -= 0.01f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_D))
        {
            camera_position[0] += 0.01f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_E))
        {
            camera_position[1] += 0.01f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_Q))
        {
            camera_position[1] -= 0.01f;
        }

        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_UP))
        {
            camera_rotation[0] += 0.5f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_DOWN))
        {
            camera_rotation[0] -= 0.5f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_RIGHT))
        {
            camera_rotation[1] -= 0.5f;
        }
        if (GraphicsEngine::Input::IsKeyPressed(GraphicsEngine::KeyCode::KEY_LEFT))
        {
            camera_rotation[1] += 0.5f;
        }
    }

    virtual void on_ui_draw() override
    {
        ImGui::Begin("Editor");
        ImGui::SliderFloat3("camera position", camera_position, -10.f, 10.f);
        ImGui::SliderFloat3("camera rotation", camera_rotation, 0, 360.f);
        ImGui::Checkbox("Perspective camera", &perspective_camera);
        ImGui::End();
    }


};

int main() {
    std::cout << "Hello from Simple Engine Editor" << std::endl;
    auto pEngineEditor = std::make_unique<EngineEditor>();

    int returnCode = pEngineEditor->Run(1024, 768, "EngineEditor");

    //std::cin.get();

    return returnCode;
}
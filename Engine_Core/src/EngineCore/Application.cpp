//
// Created by Azun on 02.02.2026.
//

#include "EngineCore/Application.h"
#include "EngineCore/Log.hpp"

#include "EngineCore/Window.h"


namespace Engine {
    Application::Application() {
        LOG_INFO("Creating Engine Application!");
    }

    Application::~Application() {
        LOG_INFO("Destroy Engine Application!");
    }

    int Application::Run(unsigned int window_width, unsigned int window_height, const char *title) {
        m_pWindow = std::make_unique<Window>(window_width, window_height, title);

        while (true) {
            m_pWindow->on_update();
            on_update();
        }

        return 0;
    }
}

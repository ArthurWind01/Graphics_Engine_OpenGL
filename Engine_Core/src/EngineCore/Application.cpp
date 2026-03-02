//
// Created by Azun on 02.02.2026.
//

#include "EngineCore/Application.h"
#include "EngineCore/Log.hpp"
#include "EngineCore/Event.h"

#include "EngineCore/Window.h"


namespace GraphicsEngine {
    Application::Application() {
        LOG_INFO("Creating Engine Application!");
    }

    Application::~Application() {
        LOG_INFO("Destroy Engine Application!");
    }

    int Application::Run(unsigned int window_width, unsigned int window_height, const char *title) {
        m_pWindow = std::make_unique<Window>(window_width, window_height, title);

        m_event_dispatcher.add_event_listener<EventMouseMoved>(
            [](EventMouseMoved &event) {
                LOG_INFO("[Resized] Changed size to {0}x{1}", event.x, event.y);
            });
        m_event_dispatcher.add_event_listener<EventWindowResize>(
            [](EventWindowResize &event) {
                LOG_INFO("[Resized] Changed size to {0}x{1}", event.height, event.height);
            });

        m_event_dispatcher.add_event_listener<EventWindowClose>(
            [&](EventWindowClose &event) {
                LOG_INFO("[WindowClose]");
                m_bCloseWindow = true;
            });

        m_pWindow->set_event_callback(
            [&](BaseEvent   &event) {
                m_event_dispatcher.dispatch_event(event);
            });

        while (!m_bCloseWindow) {
            m_pWindow->on_update();
            on_update();
        }
        m_pWindow = nullptr;

        return 0;
    }
}

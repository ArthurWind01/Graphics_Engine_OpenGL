//
// Created by Azun on 02.02.2026.
//
#pragma once
#ifndef GRAPHICS_ENGINE_OPENGL_APPLICATION_H
#define GRAPHICS_ENGINE_OPENGL_APPLICATION_H
#include <memory>

#include "Camera.h"
#include "Event.h"

namespace GraphicsEngine {
    class Application {
    public:
        Application();
        virtual ~Application();

        Application(const Application &) = delete;
        Application &operator=(const Application &) = delete;
        Application(Application &&) = delete;
        Application &operator=(Application &&) = delete;

        int Run(unsigned int window_width, unsigned int window_height, const char *title);

        virtual void on_update() = 0;

        virtual void on_ui_draw() = 0;

        float camera_position[3] = {0.0f, 0.0f, 1.0f};
        float camera_rotation[3] = {0.0f, 0.0f, 0.0f};
        bool perspective_camera  = true;
        Camera camera;

    private:
        std::unique_ptr<class Window> m_pWindow;

        EventDispatcher m_event_dispatcher;
        bool m_bCloseWindow = false;
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_APPLICATION_H

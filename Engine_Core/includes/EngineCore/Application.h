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
        void close();

        virtual void on_update() = 0;
        virtual void on_ui_draw() = 0;

        virtual void on_mouse_button_event(const MouseButton button_code,
                                           const double x_pos,
                                           const double y_pos,
                                           const bool presed) = 0;

        glm::vec2 get_current_cursor_position() const;

        Camera camera{glm::vec3(-5.f, 0.f, 0.f)};

        float light_source_position[3] = { 0.f, 0.f, 0.f };
        float light_source_color[3] = { 1.f, 1.f, 1.f };
        float ambient_factor = 0.1f;
        float diffuse_factor = 1.0f;
        float specular_factor = 0.5f;
        float shininess = 32.f;

    private:
        void draw();

        std::unique_ptr<class Window> m_pWindow;

        EventDispatcher m_event_dispatcher;
        bool m_bCloseWindow = false;
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_APPLICATION_H

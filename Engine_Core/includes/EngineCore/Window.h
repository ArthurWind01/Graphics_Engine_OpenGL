//
// Created by Azun on 04.02.2026.
//
#pragma once
#include "Event.h"
#include <glm/ext/vector_float2.hpp>

#ifndef GRAPHICS_ENGINE_OPENGL_WINDOW_H
#define GRAPHICS_ENGINE_OPENGL_WINDOW_H


struct GLFWwindow;

namespace GraphicsEngine {
    class Window {
    public:
        using EventCallbackFn = std::function<void(BaseEvent &)>;

        Window(unsigned int window_width, unsigned int window_height, const char *title);

        ~Window();

        Window() = delete;

        Window(const Window &) = delete;

        Window &operator=(const Window &) = delete;

        Window(Window &&) = delete;

        void on_update();

        unsigned int get_width() const { return m_data.width; }
        unsigned int get_height() const { return m_data.height; }
        glm::vec2 get_current_cursor_position() const;

        void set_event_callback(const EventCallbackFn &callback) {
            m_data.callback = callback;
        }

    private:
        struct WindowData {
            unsigned int width;
            unsigned int height;
            std::string title;
            EventCallbackFn callback;
        };

        GLFWwindow *m_window = nullptr;

        WindowData m_data;


        int init();

        void shutdown();
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_WINDOW_H

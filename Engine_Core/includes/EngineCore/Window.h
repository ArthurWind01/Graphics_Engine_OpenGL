//
// Created by Azun on 04.02.2026.
//
#pragma once


#ifndef GRAPHICS_ENGINE_OPENGL_WINDOW_H
#define GRAPHICS_ENGINE_OPENGL_WINDOW_H

struct GLFWwindow;

namespace Engine {
    class Window {
    public:
        Window(unsigned int window_width, unsigned int window_height, const char *title);

        ~Window();

        Window() = delete;

        Window(const Window &) = delete;

        Window &operator=(const Window &) = delete;

        Window(Window &&) = delete;

        void on_update();

        unsigned int get_window_width();

        unsigned int get_window_height();

    private:
        GLFWwindow *m_window;
        unsigned int m_window_width;
        unsigned int m_window_height;
        std::string m_window_title;

        int init();

        void shutdown();
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_WINDOW_H

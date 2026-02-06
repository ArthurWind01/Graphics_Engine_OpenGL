//
// Created by Azun on 04.02.2026.
//

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include "EngineCore\Log.hpp"

#include "EngineCore\Window.h"

namespace Engine {
    static bool s_GLFW_initialized = false;


    Window::Window(unsigned int window_width, unsigned int window_height, const char *title)
        : m_data({window_width, window_height, title}) {
        int result = init();
    }

    Window::~Window() {
        shutdown();
    }

    int Window::init() {
        LOG_INFO("Creating window '{2}' with size {0}x{1}", m_data.width, m_data.height, m_data.title);

        if (!s_GLFW_initialized) {
            if (!glfwInit()) {
                LOG_FATAL("Failed to initialize GLFW");

                return -1;
            }
            s_GLFW_initialized = true;
        }

        m_window = glfwCreateWindow(m_data.width, m_data.height, m_data.title.c_str(), nullptr, nullptr);

        if (!m_window) {
            LOG_FATAL("Can't create window {0} with size {1}x{2}", m_data.title, m_data.width, m_data.height);
            glfwTerminate();
            return -1;
        }

        glfwMakeContextCurrent(m_window);

        if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
            LOG_FATAL("Failed to initialize GLAD");
            return -1;
        }
        glfwSetWindowUserPointer(m_window, &m_data);

        glfwSetWindowSizeCallback(m_window, [](GLFWwindow *window, int width, int height) {
            WindowData &data = *static_cast<WindowData *>(glfwGetWindowUserPointer(window));
            data.width = width;
            data.height = height;

            EventWindowResize event(width, height);
            data.callback(event);
        });

        glfwSetCursorPosCallback(m_window, [](GLFWwindow *window, double x, double y) {
            WindowData &data = *static_cast<WindowData *>(glfwGetWindowUserPointer(window));

            EventMouseMoved event(x, y);
            data.callback(event);
        });

        glfwSetWindowCloseCallback(m_window, [](GLFWwindow *window) {
            WindowData &data = *static_cast<WindowData *>(glfwGetWindowUserPointer(window));

            EventWindowClose event;
            data.callback(event);
        });


        return 0;
    }

    void Window::shutdown() {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void Window::on_update() {
        glClearColor(0.4, 0.5, 0.6, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

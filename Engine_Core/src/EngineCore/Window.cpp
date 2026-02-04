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
        : m_window_width(window_width),
          m_window_height(window_height),
          m_window_title(std::move(title))
    {
        int result = init();
    }

    Window::~Window() {
        shutdown();
    }

    int Window::init() {
        LOG_INFO("Creating window '{0}' with size {1}x{2}", m_window_title, m_window_width, m_window_height);

        if (!s_GLFW_initialized) {
            if (!glfwInit()) {
                LOG_FATAL("Failed to initialize GLFW");

                return -1;
            }
            s_GLFW_initialized = true;
        }

        m_window = glfwCreateWindow(m_window_width, m_window_height, m_window_title.c_str(), nullptr, nullptr);

        if (!m_window) {

            LOG_FATAL("Can't create window {0} with size {1}x{2}", m_window_title, m_window_width, m_window_height);
            glfwTerminate();
            return -1;
        }

        glfwMakeContextCurrent(m_window);

        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
            LOG_FATAL("Failed to initialize GLAD");
            return -1;
        }

        return 0;
    }

    void Window::shutdown() {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void Window::on_update() {
        glClearColor(0.4,0.5,0.6,0);
        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

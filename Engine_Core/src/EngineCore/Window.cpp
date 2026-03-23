//
// Created by Azun on 04.02.2026.
//

#include <GLFW/glfw3.h>
#include <string>

#include <imgui/imgui.h>

#include "EngineCore/Modules/UIModule.h"

#include "EngineCore\Log.hpp"

#include "EngineCore\Window.h"

#include "Rendering/OpenGL/Renderer_OpenGL.h"


namespace GraphicsEngine {
    Window::Window(unsigned int window_width, unsigned int window_height, const char *title)
        : m_data({window_width, window_height, title}) {
        int result = init();
    }

    Window::~Window() {
        shutdown();
    }

    int Window::init() {
        LOG_INFO("Creating window '{2}' with size {0}x{1}", m_data.width, m_data.height, m_data.title);

        glfwSetErrorCallback([](int error_code, const char *description) {
            LOG_FATAL("GLFW Error: {0}", description);
        });

        if (!glfwInit()) {
            LOG_FATAL("Failed to initialize GLFW");
            return -1;
        }

        m_window = glfwCreateWindow(m_data.width, m_data.height, m_data.title.c_str(), nullptr, nullptr);

        if (!m_window) {
            LOG_FATAL("Can't create window {0} with size {1}x{2}", m_data.title, m_data.width, m_data.height);
            glfwTerminate();
            return -1;
        }

        glfwMakeContextCurrent(m_window);

        if (Renderer_OpenGL::init(m_window)) {
            LOG_FATAL("Failed to initialize OpenGL renderer");
            return -1;
        }
        glfwSetWindowUserPointer(m_window, &m_data);

        glfwSetKeyCallback(m_window, [](GLFWwindow *pWindow, int key, int scancode, int action, int mods) {
            WindowData &data = *static_cast<WindowData *>(glfwGetWindowUserPointer(pWindow));

            switch (action) {
                case GLFW_PRESS: {
                    EventKeyPressed event(static_cast<KeyCode>(key), false);
                    data.callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    EventKeyReleased event(static_cast<KeyCode>(key));
                    data.callback(event);
                    break;
                }
                case GLFW_REPEAT: {
                    EventKeyPressed event(static_cast<KeyCode>(key), true);
                    data.callback(event);
                    break;
                }
            }
        });

        glfwSetMouseButtonCallback(m_window,
            [](GLFWwindow* pWindow, int button, int action, int mods)
            {
                WindowData& data = *static_cast<WindowData*>(glfwGetWindowUserPointer(pWindow));
                double x_pos;
                double y_pos;
                glfwGetCursorPos(pWindow, &x_pos, &y_pos);
                switch (action)
                {
                    case GLFW_PRESS:
                    {
                        EventMouseButtonPressed event(static_cast<MouseButton>(button), x_pos, y_pos);
                        data.callback(event);
                        break;
                    }
                    case GLFW_RELEASE:
                    {
                        EventMouseButtonReleased event(static_cast<MouseButton>(button), x_pos, y_pos);
                        data.callback(event);
                        break;
                    }
                }
            }
        );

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

        glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow *pWindow, int width, int height) {
            Renderer_OpenGL::set_viewport(width, height);
        });

        UIModule::on_window_created(m_window);

        return 0;
    }

    void Window::shutdown() {
        UIModule::on_window_close();
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void Window::on_update() {
        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }

    glm::vec2 Window::get_current_cursor_position() const
    {
        double x_pos;
        double y_pos;
        glfwGetCursorPos(m_window, &x_pos, &y_pos);
        return {x_pos, y_pos};
    }
}

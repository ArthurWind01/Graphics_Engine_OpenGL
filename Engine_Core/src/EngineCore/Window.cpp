//
// Created by Azun on 04.02.2026.
//

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include "EngineCore\Log.hpp"

#include "EngineCore\Window.h"

#include "Render/OpenGL/ShaderProgram.h"
#include "Render/OpenGL/VertexBuffer.h"
#include "Render/OpenGL/VertexArray.h"

namespace GraphicsEngine {
    static bool s_GLFW_initialized = false;

    GLfloat points[] = {
        0.0f, 0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f
    };

    GLfloat colors[] = {
        1.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 1.0f
    };

    const char *vertex_shader =
            "#version 460\n"
            "layout(location = 0) in vec3 vertex_position;"
            "layout(location = 1) in vec3 vertex_color;"
            "out vec3 color;"
            "void main() {"
            "   color = vertex_color;"
            "   gl_Position = vec4(vertex_position, 1.0);"
            "}";

    const char *fragment_shader =
            "#version 460\n"
            "in vec3 color;"
            "out vec4 frag_color;"
            "void main() {"
            "   frag_color = vec4(color, 1.0);"
            "}";

    std::unique_ptr<ShaderProgram> p_shader_program;
    std::unique_ptr<VertexBuffer> p_points_vbo;
    std::unique_ptr<VertexBuffer> p_colors_vbo;
    std::unique_ptr<VertexArray> p_vao;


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

        glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow *pWindow, int width, int height) {
            glViewport(0, 0, width, height);
        });

        p_shader_program = std::make_unique<ShaderProgram>(vertex_shader, fragment_shader);
        if (!p_shader_program->isCompiled()) {
            return false;
        }

        p_points_vbo = std::make_unique<VertexBuffer>(points, sizeof(points));
        p_colors_vbo = std::make_unique<VertexBuffer>(colors, sizeof(colors));
        p_vao = std::make_unique<VertexArray>();


        p_vao->add_buffer(*p_points_vbo);
        p_vao->add_buffer(*p_colors_vbo);


        return 0;
    }

    void Window::shutdown() {
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }

    void Window::on_update() {
        glClearColor(0.4, 0.5, 0.6, 0);
        glClear(GL_COLOR_BUFFER_BIT);


        p_shader_program->bild();
        p_vao->bind();
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(m_window);
        glfwPollEvents();
    }
}

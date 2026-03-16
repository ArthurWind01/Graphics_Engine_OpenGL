//
// Created by Azun on 12.02.2026.
//

#include "ShaderProgram.h"

#include "EngineCore/Log.hpp"
#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

namespace GraphicsEngine {

    bool create_shader(const char *source, GLenum type, GLuint &shader_id) {
        shader_id = glCreateShader(type);
        glShaderSource(shader_id, 1, &source, nullptr);
        glCompileShader(shader_id);

        GLint success;
        glGetShaderiv(shader_id, GL_COMPILE_STATUS, &success);
        if (success == GL_FALSE) {
            char info_log[1024];
            glGetShaderInfoLog(shader_id, 1024, nullptr, info_log);

            LOG_ERROR("Shader compilation failed: " + std::string(info_log));
            return false;
        }
        return true;
    }

    ShaderProgram::ShaderProgram(const char *vertex_path, const char *fragment_path) {
        GLuint vertex_shader_id = 0;
        if (!create_shader(vertex_path, GL_VERTEX_SHADER, vertex_shader_id)) {
            LOG_ERROR("Vertex shader creation failed: " + std::string(vertex_path));
            glDeleteShader(vertex_shader_id);
            return;
        }

        GLuint fragment_shader_id = 0;
        if (!create_shader(fragment_path, GL_FRAGMENT_SHADER, fragment_shader_id)) {
            LOG_ERROR("Fragment shader creation failed: " + std::string(fragment_path));
            glDeleteShader(fragment_shader_id);
            return;
        }

        m_id = glCreateProgram();
        glAttachShader(m_id, vertex_shader_id);
        glAttachShader(m_id, fragment_shader_id);
        glLinkProgram(m_id);

        GLint success;
        glGetProgramiv(m_id, GL_LINK_STATUS, &success);
        if (success == GL_FALSE) {
            char info_log[1024];
            glGetProgramInfoLog(m_id, 1024, nullptr, info_log);
            LOG_FATAL("Program linking failed: " + std::string(info_log));
            glDeleteProgram(m_id);
            m_id = 0;
            glDeleteShader(vertex_shader_id);
            glDeleteShader(fragment_shader_id);
            return;
        }
        else {
            m_isCompiled = true;
        }

        glDetachShader(m_id, vertex_shader_id);
        glDetachShader(m_id, fragment_shader_id);
        glDeleteShader(vertex_shader_id);
        glDeleteShader(fragment_shader_id);

    }

    ShaderProgram::~ShaderProgram() {
        glDeleteProgram(m_id);
    }

    void ShaderProgram::bind() const {
        glUseProgram(m_id);
    }

    void ShaderProgram::unbind() const {
        glUseProgram(0);
    }

    ShaderProgram& ShaderProgram::operator=(ShaderProgram&& shaderProgram) {
        glDeleteProgram(m_id);
        m_isCompiled = shaderProgram.m_isCompiled;
        m_id = shaderProgram.m_id;

        shaderProgram.m_id = 0;
        shaderProgram.m_isCompiled = false;
        return *this;
    }

    ShaderProgram::ShaderProgram(ShaderProgram &&shaderProgram) {
        m_id = shaderProgram.m_id;
        m_isCompiled = shaderProgram.m_isCompiled;

        shaderProgram.m_id = 0;
        shaderProgram.m_isCompiled = false;

    }

    void ShaderProgram::setMatrix4(const char* name, const glm::mat4& matrix) const
    {
        glUniformMatrix4fv(glGetUniformLocation(m_id, name), 1, GL_FALSE, glm::value_ptr(matrix));
    }
}

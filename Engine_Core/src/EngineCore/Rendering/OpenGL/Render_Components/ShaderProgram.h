//
// Created by Azun on 12.02.2026.
//

#ifndef GRAPHICS_ENGINE_OPENGL_SHADERPROGRAM_H
#define GRAPHICS_ENGINE_OPENGL_SHADERPROGRAM_H

#include <glm/mat4x4.hpp>

namespace GraphicsEngine {
    class ShaderProgram {
    public:
        ShaderProgram(const char *vertex_shader_src, const char *fragment_shader_src);

        ShaderProgram &operator=(ShaderProgram &&shaderProgram);
        ShaderProgram(ShaderProgram &&);
        ~ShaderProgram();
        ShaderProgram() = delete;
        ShaderProgram(const ShaderProgram &) = delete;
        ShaderProgram &operator=(const ShaderProgram &) = delete;

        void bind() const;

        void unbind() const;


        bool is_compiled() const { return m_is_compiled; }
        void set_matrix4(const char* name, const glm::mat4& matrix) const;
        void set_int(const char* name, const int value) const;
        void set_float(const char* name, const float value) const;
        void set_vec3(const char* name, const glm::vec3& value) const;
    private:
        bool m_is_compiled = false;
        unsigned int m_id = 0;
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_SHADERPROGRAM_H

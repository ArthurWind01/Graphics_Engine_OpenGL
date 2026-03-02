//
// Created by Azun on 12.02.2026.
//

#ifndef GRAPHICS_ENGINE_OPENGL_SHADERPROGRAM_H
#define GRAPHICS_ENGINE_OPENGL_SHADERPROGRAM_H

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

        void bild() const;

        void unbind() const;


        bool isCompiled() const { return m_isCompiled; };

    private:
        bool m_isCompiled = false;
        unsigned int m_id = 0;
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_SHADERPROGRAM_H

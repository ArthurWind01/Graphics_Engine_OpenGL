//
// Created by Azun on 18.03.2026.
//

#ifndef GRAPHICS_ENGINE_OPENGL_TEXTURE2D_H
#define GRAPHICS_ENGINE_OPENGL_TEXTURE2D_H

namespace GraphicsEngine {
    class Texture2D {
    public:
        Texture2D(const unsigned char *data, const unsigned int width, const unsigned int height);
        ~Texture2D();

        Texture2D(const Texture2D &) = delete;
        Texture2D &operator=(const Texture2D &) = delete;
        Texture2D &operator=(Texture2D &&) noexcept;
        Texture2D(Texture2D &&) noexcept;

        void bind(const unsigned int unit) const;

    private:
        unsigned int m_id = 0;
        unsigned int m_width = 0;
        unsigned int m_height = 0;
    };
}


#endif //GRAPHICS_ENGINE_OPENGL_TEXTURE2D_H

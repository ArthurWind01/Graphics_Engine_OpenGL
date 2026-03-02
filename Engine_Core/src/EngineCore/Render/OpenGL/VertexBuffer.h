//
// Created by Azun on 21.02.2026.
//

#ifndef GRAPHICS_ENGINE_OPENGL_VERTEXBUFFER_H
#define GRAPHICS_ENGINE_OPENGL_VERTEXBUFFER_H

#include <cstdint>

namespace GraphicsEngine {

    class VertexBuffer {
    public:

        enum class EUsage {
            Static,
            Dynamic,
            Stream
        };

        VertexBuffer(const void* data, const std::size_t size, const EUsage usage = EUsage::Static );
        ~VertexBuffer();

        VertexBuffer(const VertexBuffer&) = delete;
        VertexBuffer& operator=(const VertexBuffer&) = delete;
        VertexBuffer& operator=(VertexBuffer&& vertexBuffer) noexcept;
        VertexBuffer(VertexBuffer&& vertexBuffer) noexcept;

        void bind() const;
        static void unbind();

    private:
        unsigned int m_id = 0;
    };

}


#endif //GRAPHICS_ENGINE_OPENGL_VERTEXBUFFER_H
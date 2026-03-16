//
// Created by Azun on 02.03.2026.
//

#ifndef GRAPHICS_ENGINE_OPENGL_VERTEXARRAY_H
#define GRAPHICS_ENGINE_OPENGL_VERTEXARRAY_H
#include "VertexBuffer.h"
#include "IndexBuffer.h"

namespace GraphicsEngine {
    class VertexArray {
    public:
        VertexArray();
        ~VertexArray();

        VertexArray(const VertexArray&) = delete;
        VertexArray& operator=(const VertexArray&) = delete;
        VertexArray& operator=(VertexArray&& vertexArray) noexcept;
        VertexArray(VertexArray&& vertexArray) noexcept;

        void set_index_buffer(const GraphicsEngine::IndexBuffer& index_buffer );
        void add_vertex_buffer(const GraphicsEngine::VertexBuffer& vertex_buffer );

        void bind() const;
        static void unbind();

        size_t get_indices_count() const{return m_indices_count;}

        private:

        unsigned int m_id = 0;
        unsigned int m_element_count = 0;
        unsigned int m_indices_count  = 0;

    };

}


#endif //GRAPHICS_ENGINE_OPENGL_VERTEXARRAY_H
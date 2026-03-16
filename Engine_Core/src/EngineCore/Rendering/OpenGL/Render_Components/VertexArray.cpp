//
// Created by Azun on 02.03.2026.
//

#include "VertexArray.h"

#include "EngineCore/Log.hpp"

#include "glad/glad.h"

namespace GraphicsEngine {

    VertexArray::VertexArray() {
        glGenVertexArrays(1, &m_id);
    }

    VertexArray::~VertexArray() {
        glDeleteVertexArrays(1, &m_id);
    }

    VertexArray::VertexArray(VertexArray&& vertex_array) noexcept
    : m_id(vertex_array.m_id), m_element_count(vertex_array.m_element_count)
    {
        vertex_array.m_id = 0;
        vertex_array.m_element_count = 0;
    }

    VertexArray& VertexArray::operator=(VertexArray&& vertex_array) noexcept {
        m_id = vertex_array.m_id;
        m_element_count = vertex_array.m_element_count;
        vertex_array.m_id = 0;
        vertex_array.m_element_count = 0;
        return *this;
    }

    void VertexArray::bind() const {
        glBindVertexArray(m_id);
    }
    void VertexArray::unbind() {
        glBindVertexArray(0);
    }

    void VertexArray::add_vertex_buffer(const GraphicsEngine::VertexBuffer &vertex_buffer) {
        bind();
        vertex_buffer.bind();

        for (const BufferElement& current_element: vertex_buffer.get_buffer_layout().get_elements()) {
            glEnableVertexAttribArray(m_element_count);
            glVertexAttribPointer(
                m_element_count,
                static_cast<GLint>(current_element.component_count),
                current_element.component_type,
                GL_FALSE,
                static_cast<GLsizei>(vertex_buffer.get_buffer_layout().get_stride()),
                reinterpret_cast<const void*>(current_element.offset));
            m_element_count++;
        }
    }

    void VertexArray::set_index_buffer(const  GraphicsEngine::IndexBuffer &index_buffer) {
        bind();
        index_buffer.bind();
        m_indices_count = index_buffer.get_count();
    }
}

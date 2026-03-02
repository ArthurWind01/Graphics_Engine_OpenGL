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

    void VertexArray::add_buffer(GraphicsEngine::VertexBuffer &vertex_buffer) {
        bind();
        vertex_buffer.bind();

        glEnableVertexAttribArray(m_element_count);
        glVertexAttribPointer(m_element_count,3,GL_FLOAT,GL_FALSE,0,nullptr);

        ++m_element_count;
    }
}

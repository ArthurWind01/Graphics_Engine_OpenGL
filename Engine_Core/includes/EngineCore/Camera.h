//
// Created by Azun on 11.03.2026.
//
#pragma once

#ifndef GRAPHICS_ENGINE_OPENGL_CAMERA_H
#define GRAPHICS_ENGINE_OPENGL_CAMERA_H

#include "glm/fwd.hpp"
#include <glm/vec3.hpp>
#include <glm/ext/matrix_float4x4.hpp>

namespace GraphicsEngine {
    class Camera {
    public:
        enum class ProjectionMode {
            PERSPECTIVE,
            ORTHOGRAPHY
        };

        Camera(const glm::vec3& position = { 0, 0, 0 },
               const glm::vec3& rotation = { 0, 0, 0 },
               const ProjectionMode projection_mode = ProjectionMode::PERSPECTIVE);

        void set_position(glm::vec3 position);
        void set_rotation(glm::vec3 rotation);
        void set_position_and_rotation(glm::vec3 position, glm::vec3 rotation);
        void set_projection_mode(ProjectionMode projection_mode);

        glm::mat4 get_projection_matrix() const{return m_projection_matrix;};
        glm::mat4 get_view_matrix() const{return m_view_matrix;};



    private:
        void update_projection_matrix();
        void update_view_matrix();

        glm::vec3 m_position;
        glm::vec3 m_rotation;
        ProjectionMode m_projection_mode;

        glm::mat4 m_projection_matrix;
        glm::mat4 m_view_matrix;
    };
}

#endif //GRAPHICS_ENGINE_OPENGL_CAMERA_H

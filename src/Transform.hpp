#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

namespace impt {

    using glm::vec2, glm::vec3, glm::vec4;
    using glm::mat4;

    struct Transform2D {
        vec2 translate = vec2(0.f);
        vec2 scale = vec2(1.f);
        vec2 shear = vec2(0.f);
        float rotate = 0.f;

        mat4 to_matrix() const {
            const float cos_r = glm::cos(rotate);
            const float sin_r = glm::sin(rotate);

            return {
                scale.x * cos_r,
                -scale.y * (sin_r + shear.y),
                0.f, 
                0.f,

                scale.x * (sin_r + shear.x),
                scale.y * cos_r,
                0.f,
                0.f,

                0.f,
                0.f,
                1.f,
                0.f,

                translate.x,
                translate.y,
                0.f,
                1.f
            };
        }
    };

    struct Transform3D {
        vec3 translate = vec3(0.f);
        vec3 scale = vec3(1.f);
        vec3 axis = vec3(0.f, 0.f, 1.f);
        float angle = 0.f;

        mat4 to_matrix() const {
            mat4 matrix(1.f);
            matrix = glm::translate(matrix, translate);
            matrix = glm::scale(matrix, scale);
            matrix = glm::rotate(matrix, angle, axis);

            return matrix;
        }
    };

}
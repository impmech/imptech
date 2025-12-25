#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

namespace impt {

    using glm::vec2, glm::vec3;
    using glm::mat4;

    struct Camera3D {
        vec3 position = vec3(0.f, -10.f, 0.f);
        vec3 target = vec3(0.f);
        vec3 up = vec3(0.f, 0.f, 1.f);
        float fov = glm::half_pi<float>();
        float aspect_ratio = 1.f;
        float near = 0.001f;
        float far = 1000.f;

        void set_aspect_ratio(vec2 size) { aspect_ratio = size.x / size.y; }

        mat4 to_matrix() const {
            mat4 perspective = glm::perspective(fov, aspect_ratio, near, far);
            mat4 look_at = glm::lookAt(position, target, up);

            return perspective * look_at;
        }
    };

}
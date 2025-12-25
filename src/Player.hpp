#pragma once

#include <functional>

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>

#include "Camera.hpp"

namespace impt {

    using glm::vec2, glm::vec3;
    using glm::mat3, glm::mat4;

    struct Player {
        vec3 position = vec3(0);

        vec3 right = vec3(1, 0, 0);
        vec3 forward = vec3(0, 1, 0);
        vec3 up = vec3(0, 0, 1);

        vec3 velocity = vec3(0);
        float roll = 0;

        float max_velocity = 2.f;
        float acceleration_rate = 5.f;
        float look_sensitivity = 0.1f;

        int input_right = 0;
        int input_forward = 0;
        int input_up = 0;
        int input_turn_x = 0;
        int input_turn_y = 0;
        int input_roll = 0;
        vec2 input_look = vec2(0);

        Camera3D camera;

        float accelerate(float velocity, int input, float delta_time) {
            input = glm::sign(input);
            float delta = acceleration_rate * delta_time;

            if (input == 0) {
                if (velocity < 0) {
                    velocity += delta;
                    if (velocity > 0) velocity = 0;
                }
                else {
                    velocity -= delta;
                    if (velocity < 0) velocity = 0;
                }

            }
            else {
                velocity += delta * input;
                if (glm::abs(velocity) > max_velocity) velocity = max_velocity * input;
            }

            return velocity;
        }

        void move_forward() { input_forward = 1; }

        void move_backward() { input_forward = -1; }

        void move_right() { input_right = 1; }

        void move_left() { input_right = -1; }

        void move_up() { input_up = 1; }

        void move_down() { input_up = -1; }

        void turn_left() { input_turn_x = 1; }

        void turn_right() { input_turn_x = -1; }

        void turn_up() { input_turn_y = 1; }

        void turn_down() { input_turn_y = -1; }

        void roll_left() { input_roll = -1; }

        void roll_right() { input_roll = 1; }

        void update(float delta_time) {
            mat3 rotate = glm::rotate(input_turn_x * delta_time, up);
            forward = rotate * forward;
            right = rotate * right;

            rotate = glm::rotate(input_turn_y * delta_time, right);
            forward = rotate * forward;
            up = rotate * up;

            rotate = glm::rotate(input_roll * delta_time, forward);
            right = rotate * right;
            up = rotate * up;

            right = glm::normalize(right);
            forward = glm::normalize(forward);
            up = glm::normalize(up);

            velocity.x = accelerate(velocity.x, input_right, delta_time);
            velocity.y = accelerate(velocity.y, input_forward, delta_time);
            velocity.z = accelerate(velocity.z, input_up, delta_time);

            position += velocity.x * right * delta_time;
            position += velocity.y * forward * delta_time;
            position += velocity.z * up * delta_time; 

            camera.position = position;
            camera.target = position + forward;
            camera.up = up;

            input_right = 0;
            input_forward = 0;
            input_up = 0;
            input_turn_x = 0;
            input_turn_y = 0;
            input_roll = 0;
            input_look = vec2(0);
        }

        Player() { update(0); }
    };

}
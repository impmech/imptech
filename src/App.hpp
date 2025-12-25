#pragma once

#include <iostream>
#include <array>

#include "../deps/glad33/glad.h"
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

namespace impt {

    using glm::vec2, glm::vec3, glm::vec4;
    using glm::dvec2;
    using glm::ivec2;

    struct ButtonState {
        bool press = false;
        bool release = false;
        bool pressed = false;
        int modifiers = 0;
    };

    class App {
        GLFWwindow* window = nullptr;

        double prev_time = 0;
        double delta_time = 0;

        std::array<ButtonState, GLFW_KEY_LAST + 1> key_states;
        std::array<ButtonState, GLFW_MOUSE_BUTTON_LAST + 1> mouse_button_states;

        dvec2 mouse_position = dvec2(0);
        dvec2 mouse_delta = dvec2(0);
        dvec2 mouse_scroll = dvec2(0);

        static void key_callback(GLFWwindow* win, int key, int scancode, int action, int mods) {
            App* app = (App*)glfwGetWindowUserPointer(win);
            ButtonState& state = app->key_states[key];

            if (action == GLFW_PRESS) {
                state.press = true;
                state.pressed = true;
            }
            else if (action == GLFW_RELEASE) {
                state.release = true;
                state.pressed = false;
            }
            state.modifiers = mods;
        }

        static void mouse_button_callback(GLFWwindow* win, int button, int action, int mods) {
            App* app = (App*)glfwGetWindowUserPointer(win);
            ButtonState& state = app->mouse_button_states[button];

            if (action == GLFW_PRESS) {
                state.press = true;
                state.pressed = true;
            } 
            else if (action == GLFW_RELEASE) {
                state.release = true;
                state.pressed = false;
            }
            state.modifiers = mods;
        }

        static void mouse_position_callback(GLFWwindow* win, double position_x, double position_y) {
            App* app = (App*)glfwGetWindowUserPointer(win);

            dvec2 new_position = dvec2(position_x, position_y);
            app->mouse_delta = new_position - app->mouse_position;
            app->mouse_position = new_position;
        }

        static void mouse_scroll_callback(GLFWwindow* win, double offset_x, double offset_y) {
            App* app = (App*)glfwGetWindowUserPointer(win);
            app->mouse_scroll = dvec2(offset_x, offset_y);
        }

        public:
        void quit() const {
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        }

        bool run(int width, int height, const char* title, vec3 background_color = vec3(0.f, 0.f, 0.f)) {
            if (!glfwInit()) {
                std::cerr << "GLFW failed to initialize.\n";
                return false;
            }

            glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
            glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
            //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // for MacOS

            window = glfwCreateWindow(width, height, title, nullptr, nullptr);
            if (!window) {
                glfwTerminate();
                std::cerr << "GLFW failed to create a window.\n";
                return false;
            }

            glfwMakeContextCurrent(window);

            if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
                glfwDestroyWindow(window);
                glfwTerminate();
                std::cerr << "GLAD failed to initialize.\n";
                return false;
            }

            glfwSetWindowUserPointer(window, this);
            glfwSetKeyCallback(window, key_callback);
            glfwSetMouseButtonCallback(window, mouse_button_callback);
            glfwSetCursorPosCallback(window, mouse_position_callback);
            glfwSetScrollCallback(window, mouse_scroll_callback);

            set_background_color(background_color);

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            begin();

            while (!glfwWindowShouldClose(window)) {
                double current_time = glfwGetTime();
                delta_time = current_time - prev_time;
                prev_time = current_time;

                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

                update();

                glfwSwapBuffers(window);

                for (ButtonState& key: key_states) {
                    key.press = false;
                    key.release = false;
                }

                for (ButtonState& mouse_button: mouse_button_states) {
                    mouse_button.press = false;
                    mouse_button.release = false;
                }

                mouse_delta = dvec2(0);

                glfwPollEvents();
            }

            end();

            return true;
        }

        virtual void begin() {}

        virtual void update() {}

        virtual void end() {}

        void set_title(const char* title) const {
            glfwSetWindowTitle(window, title);
        }

        void set_background_color(vec3 color) const {
            glClearColor(color.r, color.g, color.b, 1.f);
        }

        void cursor_off() const {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }

        void cursor_on() const {
            glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }

        double get_delta_time() const {
            return delta_time;
        }

        ivec2 get_size() const {
            ivec2 size;
            glfwGetFramebufferSize(window, &size.x, &size.y);
            return size;
        }

        ButtonState get_key(int key) const {
            if (key >= 0 && key <= GLFW_KEY_LAST) {
                return key_states[key];
            }
            return {};
        }

        ButtonState get_mouse_button(int button) const {
            if (button >= 0 && button <= GLFW_MOUSE_BUTTON_LAST) {
                return mouse_button_states[button];
            }
            return {};
        }

        dvec2 get_mouse_position() const {
            return mouse_position;
        }

        dvec2 get_mouse_delta() const {
            return mouse_delta;
        }

        dvec2 get_mouse_scroll() const {
            return mouse_scroll;
        }
    };

}
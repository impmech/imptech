#pragma once

#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "../deps/glad33/glad.h"

namespace impt {

    using glm::vec2, glm::vec3, glm::vec4;
    using glm::mat2, glm::mat3, glm::mat4;

    class ShaderProgram {
        GLuint program = 0;

        GLuint compile(GLenum type, const char* source, bool debug = true) {
            GLuint shader = glCreateShader(type);

            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint compiled;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

            if (debug || !compiled) {
                if (compiled) std::cout << "Shader compiled successfully.\n";
                else std::cout << "Shader failed to compile.\n";

                GLint log_length = 0;
                glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_length);
                if (log_length > 0) {
                    std::vector<GLchar> log(log_length + 1);
                    glGetShaderInfoLog(shader, log_length, nullptr, log.data());
                    std::cout << log.data() << '\n';
                }
            }

            if (!compiled) {
                glDeleteShader(shader);
                shader = 0;
            }

            return shader;
        }

        public:
        void clear() {
            glDeleteProgram(program);
            program = 0;
        }

        void make(const char* vertex_src, const char* fragment_src, const char* geometry_src = nullptr, bool debug = true) {
            clear();

            GLuint vertex_shader = compile(GL_VERTEX_SHADER, vertex_src, debug);
            GLuint fragment_shader = compile(GL_FRAGMENT_SHADER, fragment_src, debug);
            GLuint geometry_shader = geometry_src ? compile(GL_GEOMETRY_SHADER, geometry_src, debug) : 0;

            if (!vertex_shader || !fragment_shader || (geometry_src && !geometry_shader)) {
                glDeleteShader(vertex_shader);
                glDeleteShader(fragment_shader);
                glDeleteShader(geometry_shader);
                return;
            }

            program = glCreateProgram();
            glAttachShader(program, vertex_shader);
            glAttachShader(program, fragment_shader);
            if (geometry_src) glAttachShader(program, geometry_shader);
            glLinkProgram(program);

            GLint linked;
            glGetProgramiv(program, GL_LINK_STATUS, &linked);

            if (debug || !linked) {
                if (linked) std::cout << "Shader program linked successfully.\n";
                else std::cout << "Shader program failed to link.\n";

                GLint log_length = 0;
                glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_length);
                if (log_length > 0) {
                    std::vector<GLchar> log(log_length + 1);
                    glGetProgramInfoLog(program, log_length, nullptr, log.data());
                    std::cout << log.data() << '\n';
                }
            }

            glDeleteShader(vertex_shader);
            glDeleteShader(fragment_shader);
            glDeleteShader(geometry_shader);

            if (!linked) clear();
        }

        GLuint locate_uniform(const char* name) const {
            return glGetUniformLocation(program, name);
        }

        void set_uniform(GLuint location, int n) const {
            glUniform1i(location, n);
        }  

        void set_uniform(GLuint location, float n) const {
            glUniform1f(location, n);
        }

        void set_uniform(GLuint location, const vec2& v) const {
            glUniform2fv(location, 1, glm::value_ptr(v));
        }

        void set_uniform(GLuint location, const vec3& v) const {
            glUniform3fv(location, 1, glm::value_ptr(v));
        }

        void set_uniform(GLuint location, const vec4& v) const {
            glUniform4fv(location, 1, glm::value_ptr(v));
        }

        void set_uniform(GLuint location, const mat2& m) const {
            glUniformMatrix2fv(location, 1, GL_FALSE, glm::value_ptr(m));
        }

        void set_uniform(GLuint location, const mat3& m) const {
            glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(m));
        }

        void set_uniform(GLuint location, const mat4& m) const {
            glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(m));
        }

        void start() const {
            glUseProgram(program);
        }

        void stop() const {
            glUseProgram(0);
        }

        GLuint get_program() const {
            return program;
        }

        ShaderProgram() {}

        ShaderProgram(const char* vertex_src, const char* fragment_src, const char* geometry_src = nullptr, bool debug = true) {
            make(vertex_src, fragment_src, geometry_src, debug);
        }

        ~ShaderProgram() {
            clear();
        }
    };

}
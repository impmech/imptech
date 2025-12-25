#pragma once

#include "Texture.hpp"
#include "Shader.hpp"
#include "Transform.hpp"

namespace impt {

    class TextureQuad {
        GLuint vao = 0;
        GLuint vbo = 0;

        public:
        void clear() {
            glDeleteBuffers(1, &vbo);
            vbo = 0;
            glDeleteVertexArrays(1, &vao);
            vao = 0;
        }

        void make(vec2 position, vec2 size) {
            clear();

            float vertices[] = {
                position.x,          position.y,           0.f, 1.f,
                position.x + size.x, position.y,           1.f, 1.f,
                position.x,          position.y + size.y,  0.f, 0.f,
                position.x + size.x, position.y + size.y,  1.f, 0.f,
            };

            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);

            glBindVertexArray(vao);

            glBindBuffer(GL_ARRAY_BUFFER, vbo);
            glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

            glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);

            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
            glEnableVertexAttribArray(1);
        }

        void draw() const {
            glBindVertexArray(vao);
            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
        }

        TextureQuad() {}

        TextureQuad(vec2 position, vec2 size) {
            make(position, size);
        }

        ~TextureQuad() {
            clear();
        }
    };

    class TextureRenderer {
        TextureQuad quad;
        ShaderProgram shader;

        GLuint unif_size = 0;
        GLuint unif_offset = 0;
        GLuint unif_projection = 0;
        GLuint unif_transform = 0;

        GLuint unif_texture = 0;
        GLuint unif_opacity = 0;
        GLuint unif_tint = 0;
        GLuint unif_overlay = 0;

        public:
        void init() {
            quad.make(vec2(-0.5f), vec2(1.0f));

            const char* vertex_shader_src = R"(
                #version 330 core

                layout (location = 0) in vec2 attr_position;
                layout (location = 1) in vec2 attr_texcoord;

                uniform vec2 unif_size;
                uniform vec2 unif_offset;
                uniform mat4 unif_projection;
                uniform mat4 unif_transform;

                out vec2 frag_texcoord;;

                void main() {
                    frag_texcoord = attr_texcoord;
                    gl_Position = unif_projection * unif_transform * vec4(attr_position * unif_size + unif_offset, 0.0, 1.0);
                }
            )";

            const char* fragment_shader_src = R"(
                #version 330 core

                out vec4 frag_color;

                in vec2 frag_texcoord;

                uniform sampler2D unif_texture;

                uniform vec4 unif_tint;
                uniform vec4 unif_overlay;
                uniform float unif_opacity;

                void main() {
                    //get texture color
                    frag_color = texture(unif_texture, frag_texcoord);
                
                    //apply tint
                    float gray = (frag_color.r + frag_color.g + frag_color.b) * 0.3333;
                    vec3 tint = unif_tint.rgb * gray;
                    frag_color.rgb = mix(frag_color.rgb, tint, unif_tint.a);

                    //apply overlay
                    frag_color.rgb = mix(frag_color.rgb, unif_overlay.rgb, unif_overlay.a);

                    //apply opacity
                    frag_color.a *= unif_opacity;
                }
            )";

            shader.make(vertex_shader_src, fragment_shader_src);

            unif_size = shader.locate_uniform("unif_size");
            unif_offset = shader.locate_uniform("unif_offset");
            unif_projection = shader.locate_uniform("unif_projection");
            unif_transform = shader.locate_uniform("unif_transform");

            unif_texture = shader.locate_uniform("unif_texture");
            unif_tint = shader.locate_uniform("unif_tint");
            unif_overlay = shader.locate_uniform("unif_overlay");
            unif_opacity = shader.locate_uniform("unif_opacity");
        }

        void set_projection(vec2 size) const {
            shader.set_uniform(unif_projection, glm::ortho(0.f, size.x, 0.f, size.y));
        }

        void set_transform(const mat4& matrix = mat4(1.f)) const {
            shader.set_uniform(unif_transform, matrix);
        }

        void set_transform(const Transform2D& transform) const {
            shader.set_uniform(unif_transform, transform.to_matrix());
        }

        void set_tint(vec4 tint = vec4(0.f)) const {
            shader.set_uniform(unif_tint, tint);
        }

        void set_overlay(vec4 overlay = vec4(0.f)) const {
            shader.set_uniform(unif_overlay, overlay);
        }

        void set_opacity(float opacity = 1.f) const {
            shader.set_uniform(unif_opacity, opacity);
        }

        void set_offset(vec2 offset = vec2(0.f)) const {
            shader.set_uniform(unif_offset, offset);
        }

        void set_texture(const Texture& texture) const {
            texture.bind();
            shader.set_uniform(unif_size, texture.get_size());
        }

        void start(vec2 canvas_size) const {
            shader.start();

            set_projection(canvas_size);
            set_transform();
            set_offset();
            set_tint();
            set_overlay();
            set_opacity();

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glDisable(GL_CULL_FACE);
            glDisable(GL_DEPTH_TEST);
        }

        void stop() const {
            shader.stop();
        }

        void draw() const {
            quad.draw();
        }

        void draw(const Texture& texture) const {
            set_texture(texture);
            quad.draw();
        }

        void draw(const Texture& texture, vec2 position, vec2 scale) const {
            set_texture(texture);
            set_transform((Transform2D){ .translate = position, .scale = scale });
            quad.draw();
        }
    };

}
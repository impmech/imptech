#pragma once

#include "Texture.hpp"
#include "Shader.hpp"
#include "Mesh.hpp"

namespace impt {

    class MeshRendererAnalytic {
        ShaderProgram shader;

        GLuint unif_projection_matrix = 0;
        GLuint unif_model_matrix = 0;
        GLuint unif_normal_matrix = 0;
        GLuint unif_wireframe_color = 0;

        public:
        void init() {
            const char* vertex_shader_src = R"(
                #version 330 core

                layout (location = 0) in vec3 attr_position;
                layout (location = 1) in vec2 attr_texcoord;
                layout (location = 2) in vec3 attr_tangent;
                layout (location = 3) in vec3 attr_bitangent;
                layout (location = 4) in vec3 attr_normal;

                out vec4 geom_tangent;
                out vec4 geom_bitangent;
                out vec4 geom_normal;

                uniform mat4 unif_projection_matrix;
                uniform mat4 unif_model_matrix;

                vec4 calc_geom_vector(vec3 vector) {
                    float vector_length = 0.25;

                    vec3 geom_vector = attr_position + vector * vector_length;
                    return unif_projection_matrix * unif_model_matrix * vec4(geom_vector, 1.0);
                }

                void main() {
                    geom_tangent = calc_geom_vector(attr_normal);
                    geom_bitangent = calc_geom_vector(attr_tangent);
                    geom_normal = calc_geom_vector(attr_bitangent);

                    gl_Position = unif_projection_matrix * unif_model_matrix * vec4(attr_position, 1.0);
                }
            )";

            const char* geometry_shader_src = R"(
                #version 330 core

                layout (triangles) in;
                layout (line_strip, max_vertices = 33) out;

                in vec4 geom_tangent[];
                in vec4 geom_bitangent[];
                in vec4 geom_normal[];

                out vec4 frag_color;

                void draw_tbn_line(vec4 position, vec4 tbn, vec4 color) {
                    frag_color = color;
                    gl_Position = position;
                    EmitVertex();
                    gl_Position = tbn;
                    EmitVertex();
                    gl_Position = position;
                    EmitVertex();
                }

                void draw_wireframe_line(vec4 position0, vec4 position1, vec4 color) {
                    frag_color = color;
                    gl_Position = position0;
                    EmitVertex();
                    gl_Position = position1;
                    EmitVertex();
                }

                void draw_segment(int i0, int i1) {
                    vec4 wireframe_color = vec4(1.0, 1.0, 0.0, 1.0);
                    vec4 tangent_color = vec4(1.0, 0.0, 0.0, 1.0);
                    vec4 bitangent_color = vec4(0.0, 1.0, 0.0, 1.0);
                    vec4 normal_color = vec4(0.0, 0.0, 1.0, 1.0);

                    draw_tbn_line(gl_in[i0].gl_Position, geom_tangent[i0], tangent_color);
                    draw_tbn_line(gl_in[i0].gl_Position, geom_bitangent[i0], bitangent_color);
                    draw_tbn_line(gl_in[i0].gl_Position, geom_normal[i0], normal_color);
                    draw_wireframe_line(gl_in[i0].gl_Position, gl_in[i1].gl_Position, wireframe_color);
                }

                void main() {
                    draw_segment(0, 1);
                    draw_segment(1, 2);
                    draw_segment(2, 0);
                }
            )";

            const char* fragment_shader_src = R"(
                #version 330 core

                in vec4 frag_color;

                out vec4 out_color;

                void main() {
                    out_color = frag_color;
                }
            )";

            shader.make(vertex_shader_src, fragment_shader_src, geometry_shader_src);

            unif_projection_matrix = shader.locate_uniform("unif_projection_matrix");
            unif_model_matrix = shader.locate_uniform("unif_model_matrix");
        }

        void set_projection(const mat4& matrix) const {
            shader.set_uniform(unif_projection_matrix, matrix);
        }

        void set_transform(const mat4& matrix = mat4(1.f)) const {
            shader.set_uniform(unif_model_matrix, matrix);
        }

        void start(const mat4& projection_matrix) const {
            shader.start();
            set_projection(projection_matrix);
            set_transform();

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glEnable(GL_CULL_FACE);
            glFrontFace(GL_CCW);
            glCullFace(GL_BACK); 

            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
        }

        void stop() const {
            shader.stop();
        }
    };

}
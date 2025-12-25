#pragma once

#include "Texture.hpp"
#include "Shader.hpp"
#include "Mesh.hpp"

namespace impt {

    using glm::vec2, glm::vec3, glm::vec4;
    using glm::mat3, glm::mat4;

    class MeshRendererVertexLighting {
        ShaderProgram shader;

        GLuint unif_projection_matrix = 0;
        GLuint unif_model_matrix = 0;
        GLuint unif_normal_matrix = 0;

        GLuint unif_texture_diffuse = 0;

        GLuint unif_light_ambient = 0;
        GLuint unif_light_direction_0 = 0;
        GLuint unif_light_direction_1 = 0;
        GLuint unif_light_color_0 = 0;
        GLuint unif_light_color_1 = 0;

        GLuint unif_tint = 0;

        bool active = false;

        public:
        void clear() {
            shader.clear();
        }

        void init() {
            const char* vertex_shader_src = R"(
                #version 330 core

                layout (location = 0) in vec3 attr_position;
                layout (location = 1) in vec2 attr_texcoord;
                layout (location = 2) in vec3 attr_tangent;
                layout (location = 3) in vec3 attr_bitangent;
                layout (location = 4) in vec3 attr_normal;

                uniform mat4 unif_projection_matrix;
                uniform mat4 unif_model_matrix;
                uniform mat3 unif_normal_matrix;

                out vec2 frag_texcoord;
                out vec3 frag_normal;

                void main() {
                    frag_texcoord = attr_texcoord;
                    frag_normal = unif_normal_matrix * attr_normal;
                    gl_Position = unif_projection_matrix * unif_model_matrix * vec4(attr_position, 1.0);
                }
            )";

            const char* fragment_shader_src = R"(
                #version 330 core

                out vec4 frag_color;

                in vec2 frag_texcoord;
                in vec3 frag_normal;

                uniform sampler2D unif_texture_diffuse;

                uniform vec3 unif_light_ambient;
                uniform vec3 unif_light_direction_0;
                uniform vec3 unif_light_direction_1;
                uniform vec3 unif_light_color_0;
                uniform vec3 unif_light_color_1;

                uniform vec4 unif_tint;

                vec3 calc_light(vec3 normal, vec3 light_direction, vec3 light_color) {
                    return light_color * max(dot(normal, light_direction), 0.0);
                }

                void main() {
                    vec3 light = unif_light_ambient;
                    light += calc_light(frag_normal, unif_light_direction_0, unif_light_color_0);
                    light += calc_light(frag_normal, unif_light_direction_1, unif_light_color_1);

                    frag_color = texture(unif_texture_diffuse, frag_texcoord);
                    frag_color.rgb *= light;
                    frag_color = mix(frag_color, unif_tint, unif_tint.a);
                }
            )";

            shader.make(vertex_shader_src, fragment_shader_src);

            unif_projection_matrix = shader.locate_uniform("unif_projection_matrix");
            unif_model_matrix = shader.locate_uniform("unif_model_matrix");
            unif_normal_matrix = shader.locate_uniform("unif_normal_matrix");

            unif_texture_diffuse = shader.locate_uniform("unif_texture_diffuse");

            unif_light_ambient = shader.locate_uniform("unif_light_ambient");
            unif_light_direction_0 = shader.locate_uniform("unif_light_direction_0");
            unif_light_direction_1 = shader.locate_uniform("unif_light_direction_1");
            unif_light_color_0 = shader.locate_uniform("unif_light_color_0");
            unif_light_color_1 = shader.locate_uniform("unif_light_color_1");

            unif_tint = shader.locate_uniform("unif_tint");

            shader.set_uniform(unif_texture_diffuse, 0);
        }

        void set_projection(const mat4& matrix = mat4(1.f)) const {
            shader.set_uniform(unif_projection_matrix, matrix);
        }

        void set_transform(const mat4& matrix = mat4(1.f)) const {
            shader.set_uniform(unif_model_matrix, matrix);
            //shader.set_uniform(unif_normal_matrix, mat3(glm::transpose(glm::inverse(matrix))));
            shader.set_uniform(unif_normal_matrix, glm::inverse(glm::mat3(matrix)));
        }

        void set_light_ambient(vec3 color = vec3(0.25f)) const {
            shader.set_uniform(unif_light_ambient, color);
        }

        void set_light_0(vec3 direction = vec3(0.577f), vec3 color = vec3(1.f, 0.95f, 0.9f)) const {
            shader.set_uniform(unif_light_direction_0, direction);
            shader.set_uniform(unif_light_color_0, color);
        }

        void set_light_1(vec3 direction = vec3(-0.577f), vec3 color = vec3(0.1f, 0.1f, 0.2f)) const {
            shader.set_uniform(unif_light_direction_1, direction);
            shader.set_uniform(unif_light_color_1, color);
        }

        void set_tint(vec4 color = vec4(0.f)) const {
            shader.set_uniform(unif_tint, color);
        }

        void set_diffuse(const Texture& diffuse_texture) const {
            diffuse_texture.bind(0);
        }

        void start(const mat4& projection_matrix) {
            shader.start();
            active = true;

            set_projection(projection_matrix);
            set_transform();
            set_light_ambient();
            set_light_0();
            set_light_1();
            set_tint();

            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glEnable(GL_CULL_FACE);
            glFrontFace(GL_CCW);
            glCullFace(GL_BACK); 

            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
        }

        void stop() {
            shader.stop();
            active = false;
        }

        void draw(const Mesh& mesh) const {
            mesh.draw();
        }

        void draw(const std::vector<Mesh>& meshes) {
            for (const Mesh& mesh: meshes) mesh.draw();
        }

        ~MeshRendererVertexLighting() { clear(); }
    };

}

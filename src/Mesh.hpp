#pragma once

#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtx/string_cast.hpp>

#include "../deps/glad33/glad.h"
#include "../deps/lodepng.h"

#include "Shader.hpp"
#include "Texture.hpp"

namespace impt {

    using glm::vec2, glm::vec3, glm::vec4;
    using glm::mat4;

    struct MeshVertex {
        vec3 position = vec3(0.f);
        vec2 texcoord = vec2(0.f);
        vec3 tangent = vec3(0.f);
        vec3 bitangent = vec3(0.f);
        vec3 normal = vec3(0.f);
    };

    using MeshIndex = GLushort;

    struct MeshData {
        std::vector<MeshVertex> vertices;
        std::vector<MeshIndex> indices;

        void clear() {
            vertices.clear();
            indices.clear();
        }

        MeshIndex get_next_index() const {
            if (indices.empty()) return 0;

            MeshIndex next_index = 1;
            for (MeshIndex index: indices) 
                if (index >= next_index) next_index = index + 1;

            return next_index;
        }

        void append(const MeshData& append_data) {
            vertices.reserve(vertices.size() + append_data.vertices.size());
            indices.reserve(indices.size() + append_data.indices.size());

            MeshIndex start_index = get_next_index();
            for (const MeshVertex& vertex: append_data.vertices) vertices.push_back(vertex);
            for (MeshIndex index: append_data.indices) indices.push_back(start_index + index);
        }

        void push_triangle(vec3 p0, vec3 p1, vec3 p2, vec2 t0, vec2 t1, vec2 t2, bool indexed = true) {
            vertices.push_back({ .position = p0, .texcoord = t0 });
            vertices.push_back({ .position = p1, .texcoord = t1 });
            vertices.push_back({ .position = p2, .texcoord = t2 });

            if (indexed) {
                MeshIndex start_index = get_next_index();
                indices.push_back(start_index++);
                indices.push_back(start_index++);
                indices.push_back(start_index++);
            }
        }

        void calculate_tbn() {
            for (MeshVertex& vertex: vertices) { 
                vertex.tangent = vec3(0); 
                vertex.bitangent = vec3(0); 
                vertex.normal = vec3(0); 
            }

            for (size_t i = 0; i < indices.size(); i += 3) {
                MeshVertex& v0 = vertices[indices[i + 0]];
                MeshVertex& v1 = vertices[indices[i + 1]];
                MeshVertex& v2 = vertices[indices[i + 2]];

                vec3 edge0 = v1.position - v0.position;
                vec3 edge1 = v2.position - v0.position;

                vec2 delta_texcoord0 = v1.texcoord - v0.texcoord;
                vec2 delta_texcoord1 = v2.texcoord - v0.texcoord;

                float f = 1.0f / (delta_texcoord0.x * delta_texcoord1.y - delta_texcoord1.x * delta_texcoord0.y);

                vec3 tangent = glm::normalize(vec3(
                    f * (delta_texcoord1.y * edge0.x - delta_texcoord0.y * edge1.x),
                    f * (delta_texcoord1.y * edge0.y - delta_texcoord0.y * edge1.y),
                    f * (delta_texcoord1.y * edge0.z - delta_texcoord0.y * edge1.z)
                ));

                vec3 bitangent = glm::normalize(vec3(
                    f * (-delta_texcoord1.x * edge0.x + delta_texcoord0.x * edge1.x),
                    f * (-delta_texcoord1.x * edge0.y + delta_texcoord0.x * edge1.y),
                    f * (-delta_texcoord1.x * edge0.z + delta_texcoord0.x * edge1.z)
                ));

                vec3 normal = glm::normalize(glm::cross(edge0, edge1));

                v0.tangent += tangent;
                v0.bitangent += bitangent;
                v0.normal += normal;

                v1.tangent += tangent;
                v1.bitangent += bitangent;
                v1.normal += normal;

                v2.tangent += tangent;
                v2.bitangent += bitangent;
                v2.normal += normal;
            }

            for (MeshVertex& vertex: vertices) {
                vertex.tangent = glm::normalize(vertex.tangent);
                vertex.bitangent = glm::normalize(vertex.bitangent);
                vertex.normal = glm::normalize(vertex.normal);
            }
            /*
            void calculate_TBN_for_triangle(Vertex& v0, Vertex& v1, Vertex& v2) {
                glm::vec3 edge1 = v1.position - v0.position;
                glm::vec3 edge2 = v2.position - v0.position;

                glm::vec2 deltaUV1 = v1.uv - v0.uv;
                glm::vec2 deltaUV2 = v2.uv - v0.uv;

                float f = 1.0f / (deltaUV1.x * deltaUV2.y - deltaUV2.x * deltaUV1.y);

                v0.tangent = v1.tangent = v2.tangent = glm::normalize(glm::vec3(
                    f * (deltaUV2.y * edge1.x - deltaUV1.y * edge2.x),
                    f * (deltaUV2.y * edge1.y - deltaUV1.y * edge2.y),
                    f * (deltaUV2.y * edge1.z - deltaUV1.y * edge2.z)
                ));

                v0.bitangent = v1.bitangent = v2.bitangent = glm::normalize(glm::vec3(
                    f * (-deltaUV2.x * edge1.x + deltaUV1.x * edge2.x),
                    f * (-deltaUV2.x * edge1.y + deltaUV1.x * edge2.y),
                    f * (-deltaUV2.x * edge1.z + deltaUV1.x * edge2.z)
                ));
            }
            */
        }

        void translate(vec3 translation) {
            for (MeshVertex& vertex: vertices) vertex.position += translation;
        }

        void scale(vec3 factor) {
            vec3 inverse = 1.f / factor;

            for (MeshVertex& vertex: vertices) {
                vertex.position *= factor;

                vertex.tangent *= inverse;
                vertex.bitangent *= inverse;
                vertex.normal *= inverse;

                vertex.tangent = glm::normalize(vertex.tangent);
                vertex.bitangent = glm::normalize(vertex.bitangent);
                vertex.normal = glm::normalize(vertex.normal);
            }
        }

        void apply_matrix(const mat4& matrix, float w = 1.f) {
            for (MeshVertex& vertex: vertices) {
                vertex.position = matrix * vec4(vertex.position, w);
            }
        }

        static MeshData plane(vec3 position, vec2 size, vec3 tangent, vec3 bitangent, int divisions) {
            MeshData mesh_data;
            mesh_data.vertices.reserve((divisions + 1) * (divisions + 1));
            mesh_data.indices.reserve(divisions * divisions * 6);

            tangent = glm::normalize(tangent);
            bitangent = glm::normalize(bitangent);
            vec3 normal = glm::normalize(glm::cross(tangent, bitangent));

            vec3 start = position - tangent * size.x * 0.5f - bitangent * size.y * 0.5f;
            vec2 stride = size / float(divisions);

            for (int y = 0; y <= divisions; y++) {
                for (int x = 0; x <= divisions; x++) {
                    MeshVertex vertex;
                    vertex.position = start + tangent * stride.x * float(x) + bitangent * stride.y * float(y);
                    vertex.texcoord = vec2(float(x) / divisions, float(divisions - y) / divisions);
                    vertex.tangent = tangent;
                    vertex.bitangent = bitangent;
                    vertex.normal = normal;

                    mesh_data.vertices.push_back(vertex);
                }
            }

            for (int y = 0; y < divisions; y++) {
                for (int x = 0; x < divisions; x++) {
                    MeshIndex v0 = y * (divisions + 1) + x;
                    MeshIndex v1 = v0 + 1;
                    MeshIndex v2 = v1 + divisions + 1;
                    MeshIndex v3 = v2 - 1;

                    mesh_data.indices.push_back(v0);
                    mesh_data.indices.push_back(v1);
                    mesh_data.indices.push_back(v2);

                    mesh_data.indices.push_back(v2);
                    mesh_data.indices.push_back(v3);
                    mesh_data.indices.push_back(v0);
                }
            }

            return mesh_data;
        }

        static MeshData box(vec3 position, vec3 size, int divisions) {
            MeshData mesh_data;

            mesh_data.append(plane(vec3(-0.5f, 0, 0), vec2(1), vec3(0, -1, 0), vec3(0, 0, 1), divisions));
            mesh_data.append(plane(vec3(0, -0.5f, 0), vec2(1), vec3(1, 0, 0), vec3(0, 0, 1), divisions));
            mesh_data.append(plane(vec3(0.5f, 0, 0), vec2(1), vec3(0, 1, 0), vec3(0, 0, 1), divisions));
            mesh_data.append(plane(vec3(0, 0.5f, 0), vec2(1), vec3(-1, 0, 0), vec3(0, 0, 1), divisions));
            mesh_data.append(plane(vec3(0, 0, -0.5f), vec2(1), vec3(1, 0, 0), vec3(0, -1, 0), divisions));
            mesh_data.append(plane(vec3(0, 0, 0.5f), vec2(1), vec3(1, 0, 0), vec3(0, 1, 0), divisions));

            mesh_data.scale(size);
            mesh_data.translate(position);

            return mesh_data;
        }

        static MeshData ellipsoid(vec3 position, vec3 size, int divisions) {
            MeshData mesh_data = box(vec3(0), vec3(1), divisions); 

            for (MeshVertex& vertex: mesh_data.vertices) 
                vertex.position = glm::normalize(vertex.position);

            mesh_data.scale(size);
            mesh_data.calculate_tbn();
            mesh_data.translate(position);

            return mesh_data;
        }

        static MeshData ellipsoid2(vec3 position, vec3 size, int divisions) {
            MeshData data = plane(vec3(0), vec2(glm::pi<float>() * 2, 1.f), vec3(1, 0, 0), vec3(0, 0, 1), divisions);

            for (MeshVertex& vertex: data.vertices) {
                vertex.position = vec3(glm::cos(vertex.position.x), glm::sin(vertex.position.x), vertex.position.z);
            }

            data.scale(size);
            data.calculate_tbn();
            data.translate(position);

            return data;
        }
    };

    class Mesh {
        GLuint vao = 0;
        GLuint vbo = 0;
        GLuint ebo = 0;

        int vertex_count = 0;
        int index_count = 0;

        public:
        void clear() {
            glDeleteBuffers(1, &vbo);
            vbo = 0;
            vertex_count = 0;

            glDeleteBuffers(1, &ebo);
            ebo = 0;
            index_count = 0;
 
            glDeleteVertexArrays(1, &vao);
            vao = 0;
        }

        void make(const MeshData& data) {
            clear();

            glGenVertexArrays(1, &vao);
            glGenBuffers(1, &vbo);

            glBindVertexArray(vao);

            glBindBuffer(GL_ARRAY_BUFFER, vbo);
            glBufferData(GL_ARRAY_BUFFER, data.vertices.size() * sizeof(MeshVertex), data.vertices.data(), GL_STATIC_DRAW);

            // .position
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)0);
            glEnableVertexAttribArray(0);

            // .texcoord
            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)(3 * sizeof(float)));
            glEnableVertexAttribArray(1);

            // .tangent
            glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)(5 * sizeof(float)));
            glEnableVertexAttribArray(2);

            // .bitangent
            glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)(8 * sizeof(float)));
            glEnableVertexAttribArray(3);

            // .normal
            glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)(11 * sizeof(float)));
            glEnableVertexAttribArray(4);

            vertex_count = data.vertices.size();

            if (!data.indices.empty()) {
                glGenBuffers(1, &ebo);
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, data.indices.size() * sizeof(MeshIndex), data.indices.data(), GL_STATIC_DRAW);

                index_count = data.indices.size();
            }
        }

        void draw_vertices(GLenum mode = GL_TRIANGLES) const {
            glBindVertexArray(vao);
            glDrawArrays(mode, 0, vertex_count);
        }

        void draw_indices(GLenum mode = GL_TRIANGLES) const {
            glBindVertexArray(vao);
            glDrawElements(mode, index_count, GL_UNSIGNED_SHORT, 0);
        }

        void draw(GLenum mode = GL_TRIANGLES) const {
            if (ebo) {
                draw_indices(mode);
            }
            else {
                draw_vertices(mode);
            }
        }

        Mesh(const MeshData& data) { make(data); }

        Mesh() {}
    };

}
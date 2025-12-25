#pragma once

#include <glm/glm.hpp>

#include "../deps/glad33/glad.h"
#include "../deps/lodepng.h"

#include "Shader.hpp"

namespace impt {
    
    using glm::ivec2;

    class Texture {
        GLuint id = 0;
        vec2 size = vec2(0);

        public:
        void clear() {
            glDeleteTextures(1, &id);
            id = 0;
            size = ivec2(0);
        }

        void make(int width, int height, const GLubyte* data, bool linear = false) {
            clear();

            glGenTextures(1, &id);
            glBindTexture(GL_TEXTURE_2D, id);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, linear ? GL_LINEAR_MIPMAP_LINEAR : GL_NEAREST_MIPMAP_NEAREST);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, linear ? GL_LINEAR : GL_NEAREST);

            //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

            size = vec2(width, height);
        }

        bool from_png(const char* filename, bool linear = false, bool debug = true) {
            std::vector<GLubyte> image;
            unsigned width, height;
            unsigned error = lodepng::decode(image, width, height, filename);
            if (error) {
                if (debug) std::cout << "Failed to load " << filename << ".\n";
                return false;
            }
            make(width, height, image.data(), linear);
            return true;
        }

        void bind(GLenum unit = GL_TEXTURE0) const {
            glActiveTexture(unit);
            glBindTexture(GL_TEXTURE_2D, id);
        }

        void unbind(GLenum unit = GL_TEXTURE0) const {
            glActiveTexture(unit);
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        GLuint get_id() const { return id; }

        bool is_made() const { return id != 0; }

        vec2 get_size() const {
            return size;
        }

        Texture() {} 

        Texture(int width, int height, const GLubyte* data, bool linear = false) {
            make(width, height, data, linear);
        }

        Texture(const char* filename, bool linear = false) {
            from_png(filename, linear);
        }

        //~Texture() { clear(); }
    };

}

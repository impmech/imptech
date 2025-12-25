#pragma once

#include <iostream>
#include <vector>

#include <glm/glm.hpp>

#include "../deps/lodepng.h"

#include "Texture.hpp"

namespace impt {

    using glm::ivec2;
    using ImageColor = glm::u8vec4; 

    class Image {
        ivec2 size = ivec2(0);
        std::vector<ImageColor> data;

        public:
        void make(int width, int height, ImageColor color = ImageColor(0)) {
            size = ivec2(width, height);
            data = std::vector<ImageColor>(width * height, color);
        }

        bool from_png(const char* filename, bool debug = true) {
            std::vector<unsigned char> png_data;
            unsigned png_width, png_height;
            unsigned error = lodepng::decode(png_data, png_width, png_height, filename);

            if (error) {
                if (debug) std::cout << "Failed to load " << filename << ".\n";
                return false;
            }

            make(png_width, png_height);
            memcpy(data.data(), png_data.data(), data.size() * 4);

            if (debug) std::cout << filename << " loaded.\n"; 
            return true;
        }

        bool to_png(const char* filename, bool debug = true) const {
            unsigned error = lodepng_encode32_file(filename, (unsigned char*)data.data(), size.x, size.y);
            if (error) {
                if (debug) std::cout << "Failed to save " << filename << ".\n";
                return false;
            }

            return true;
        }

        Texture to_texture(bool linear = false) const {
            return Texture(size.x, size.y, (GLubyte*)data.data(), linear);
        }

        ImageColor get_pixel(int x, int y) const {
            if (x < 0 || x >= size.x) return ImageColor(0);
            if (y < 0 || y >= size.y) return ImageColor(0);

            return data[y * size.x + x];
        }

        ImageColor get_pixel_wrapped(int x, int y) const {
            while (x < 0) x += size.x;
            while (x >= size.x) x -= size.x;

            while (y < 0) y += size.y;
            while (y >= size.y) y -= size.y;

            return data[y * size.x + x];
        }

        void set_pixel(int x, int y, ImageColor color) {
            if (x < 0 || x >= size.x) return;
            if (y < 0 || y >= size.y) return;

            data[y * size.x + x] = color;
        }

        void set_pixel_wrapped(int x, int y, ImageColor color) {
            while (x < 0) x += size.x;
            while (x >= size.x) x -= size.x;

            while (y < 0) y += size.y;
            while (y >= size.y) y -= size.y;

            data[y * size.x + x] = color;
        }

        Image crop(ivec2 position, ivec2 crop_size) const {
            Image cropping(size.x, size.y);

            for (int y = 0; y < crop_size.y; y++) {
                for (int x = 0; x < crop_size.x; x++) {
                    ImageColor color = get_pixel(position.x + x, position.y + y);
                    cropping.set_pixel(x, y, color);
                }
            }

            return cropping;
        }

        Image to_normal_map(int padding = 0) const {
            Image normal_map(size.x, size.y);

            for (int y = padding; y < size.y - padding; y++) {
                for (int x = padding; x < size.x - padding; x++) {
                    float height = get_pixel_wrapped(x, y).r / 255.f;

                    float height_x0 = get_pixel_wrapped(x - 1, y).r / 255.f - height;
                    float height_x1 = get_pixel_wrapped(x + 1, y).r / 255.f - height;

                    float height_y0 = get_pixel_wrapped(x, y + 1).r / 255.f - height;
                    float height_y1 = get_pixel_wrapped(x, y - 1).r / 255.f - height;

                    vec3 incline0(0, 1, height_y1);
                    vec3 incline1(-1, 0, height_x0);
                    vec3 incline2(0, -1, height_y0);
                    vec3 incline3(1, 0, height_x1);

                    vec3 normal(0);
                    normal += glm::normalize(glm::cross(incline0, incline1));
                    normal += glm::normalize(glm::cross(incline1, incline2));
                    normal += glm::normalize(glm::cross(incline2, incline3));
                    normal += glm::normalize(glm::cross(incline3, incline0));

                    normal = glm::normalize(normal);
                    normal = (normal * 0.5f + 0.5f) * 255.f;

                    ImageColor color(normal.x, normal.y, normal.z, 255);
                    normal_map.set_pixel(x, y, color);
                }
            }

            return normal_map;
        }

        ivec2 get_size() const { return size; }

        Image() {}

        Image(int width, int height, ImageColor color = ImageColor(0)) {
            make(width, height, color);
        }

        Image(const char* png_filename, bool debug = true) { 
            from_png(png_filename, debug); 
        }
    };

}
#pragma once

#include "Image.hpp"
#include "Texture.hpp"

namespace impt {

    class Font {
        std::vector<Texture> glyphs;
        ivec2 box;

        public:
        void clear() { 
            for (Texture& glyph: glyphs) glyph.clear(); 
        }

        void make(const char* atlas_png_file, int box_width, int box_height) {
            clear();

            box = ivec2(box_width, box_height);

            Image atlas(atlas_png_file);

            glyphs = std::vector<Texture>(0);
            glyphs.reserve(256);
            for (int row = 0; row < 8; row++) {
                for (int column = 0; column < 32; column++) {
                    Image glyph_image = atlas.crop(ivec2(column, row) * box, box);
                    glyphs.push_back(glyph_image.to_texture());
                }
            }
        }

        void write(const TextureRenderer& renderer, const std::string& text) {
            vec2 offset = vec2(box) * 0.5f;
            for (int c: text) {
                if (c < 0) c += 128; 
                renderer.set_offset(offset);
                renderer.draw(glyphs[c]);

                if (c == '\n') { 
                    offset.x = box.x * 0.5f;
                    offset.y -= box.y;
                }
                else offset.x += box.x;
            }
            renderer.set_offset();
        }

        ~Font() { clear(); }
    };

}
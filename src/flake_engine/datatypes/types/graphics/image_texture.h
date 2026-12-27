#pragma once

#include <string>
#include <glad/glad.h>

namespace Datatypes {
    enum ImageFilter {
        NEAREST,
        LINEAR
    };
    
    enum ImageRepeatMode {
        REPEAT,
        MIRRORED_REPEAT,
        CLAMP_TO_EDGE,
        //CLAMP_TO_BORDER
    };

    struct ImageTexture {
        std::string path = "";
        uint32_t texture_id;

        int width, height, color_channels;
        bool empty = true;

        ImageFilter filter = ImageFilter::LINEAR;
        ImageRepeatMode repeat_mode = ImageRepeatMode::REPEAT;
        unsigned char* bytes;

        GLuint gl_texture;

        void setTexture(std::string path_to_texture, uint32_t id);
        GLuint getGlTexture();
        unsigned char* getData();
        void deleteTexture();
    };
}
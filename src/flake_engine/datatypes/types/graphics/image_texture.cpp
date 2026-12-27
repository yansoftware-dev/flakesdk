#include "image_texture.h"

using namespace Datatypes;

#include <stb/stb_image.h>
#include "../../datatypes.h"

void ImageTexture::setTexture(std::string path_to_texture, uint32_t id)
{
    path = path_to_texture;
    texture_id = id;
    stbi_set_flip_vertically_on_load(true);
    bytes = stbi_load(path.c_str(), &width, &height, &color_channels, 0);
    glGenTextures(id, &gl_texture);
    empty = false;
}

GLuint ImageTexture::getGlTexture() 
{
    return gl_texture;
}

unsigned char* ImageTexture::getData()
{   
    return bytes;
}

void ImageTexture::deleteTexture()
{
    glDeleteTextures(1, &gl_texture);
    stbi_image_free(bytes);
    empty = true;
}
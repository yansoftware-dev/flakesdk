#pragma once

#include "../../datatypes.h"

namespace Datatypes {
    struct Material {
        Shader shader;
        ImageTexture texture;

        ~Material() {
            texture.deleteTexture();
        }
    };
}
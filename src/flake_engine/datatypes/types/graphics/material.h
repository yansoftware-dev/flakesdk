#pragma once

#include "../../datatypes.h"

namespace Datatypes {
    struct Material {
        Shader shader;
        ImageTexture texture;
        bool triplanar;
        glm::vec2 uv_scale{1.0f};
        glm::vec2 uv_offset{0.0f};

        ~Material() {
            texture.deleteTexture();
        }
    };
}
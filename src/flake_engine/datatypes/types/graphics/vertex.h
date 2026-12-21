#pragma once 

#include <glm/glm.hpp>
#include <glm/vec3.hpp>

namespace Datatypes {
    struct Vertex {
        glm::vec3 position;
        glm::vec3 color_rgb;
        glm::vec2 uv_position;
        uint32_t model_id;
        uint32_t texture_id;
    };
};
#pragma once

#include "vertex.h"

namespace Datatypes {
    struct Mesh {
        std::vector<Vertex> vertices;
        std::vector<uint32_t> indices;

        void makeTriangle() {
            vertices = {
                {{-0.5f,-0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, 0, 0}, // 0
                {{ 0.5f,-0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}, 0, 0}, // 1
                {{ 0.0f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.5f, 1.0f}, 0, 0}  // 2
            };
            indices = {
                0, 1, 2
            };
        }

        void makeQuad() {
            vertices = {
                {{-0.5f,-0.5f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, 0, 0}, // 0
                {{ 0.5f,-0.5f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}, 0, 0}, // 1
                {{-0.5f, 0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}, 0, 0}, // 2
                {{ 0.5f, 0.5f, 0.0f}, {1.0f, 1.0f, 0.0f}, {1.0f, 1.0f}, 0, 0}  // 3
            };
            indices = {
                0, 1, 2, // Triangle 1
                1, 3, 2  // Triangle 2
            };
        }

        void makeCube() {
            vertices = {
                // Front
                {{-0.5f,-0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, 0, 0}, // 0 front bottom left
                {{ 0.5f,-0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}, 0, 0}, // 1 front bottom right
                {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}, 0, 0}, // 2 front top left
                {{ 0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 1.0f}, {1.0f, 1.0f}, 0, 0}, // 3 front top right
                // Back
                {{-0.5f,-0.5f,-0.5f}, {0.0f, 1.0f, 1.0f}, {0.0f, 0.0f}, 0, 0}, // 4 back bottom left
                {{ 0.5f,-0.5f,-0.5f}, {1.0f, 0.0f, 1.0f}, {1.0f, 0.0f}, 0, 0}, // 5 back bottom right
                {{-0.5f, 0.5f,-0.5f}, {1.0f, 1.0f, 0.0f}, {0.0f, 1.0f}, 0, 0}, // 6 back top left
                {{ 0.5f, 0.5f,-0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}, 0, 0}, // 7 back top right
                // Top
                {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}, 0, 0}, // 8 front top left
                {{ 0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 1.0f}, {1.0f, 0.0f}, 0, 0}, // 9 front top right
                {{-0.5f, 0.5f,-0.5f}, {1.0f, 1.0f, 0.0f}, {0.0f, 1.0f}, 0, 0}, // 10 back top left
                {{ 0.5f, 0.5f,-0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}, 0, 0}, // 11 back top right
                // Bottom
                {{-0.5f,-0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}, 0, 0}, // 12 front bottom left
                {{ 0.5f,-0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}, 0, 0}, // 13 front bottom right
                {{-0.5f,-0.5f,-0.5f}, {0.0f, 1.0f, 1.0f}, {0.0f, 1.0f}, 0, 0}, // 14 back bottom left
                {{ 0.5f,-0.5f,-0.5f}, {1.0f, 0.0f, 1.0f}, {1.0f, 1.0f}, 0, 0}, // 15 back bottom right
                // Left
                {{-0.5f,-0.5f,-0.5f}, {0.0f, 1.0f, 1.0f}, {0.0f, 0.0f}, 0, 0}, // 16 back bottom left
                {{-0.5f,-0.5f, 0.5f}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}, 0, 0}, // 17 front bottom left
                {{-0.5f, 0.5f,-0.5f}, {1.0f, 1.0f, 0.0f}, {0.0f, 1.0f}, 0, 0}, // 18 back top left
                {{-0.5f, 0.5f, 0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}, 0, 0}, // 19 front top left
                // Right
                {{ 0.5f,-0.5f,-0.5f}, {1.0f, 0.0f, 1.0f}, {0.0f, 0.0f}, 0, 0}, // 20 back bottom right
                {{ 0.5f,-0.5f, 0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}, 0, 0}, // 21 front bottom right
                {{ 0.5f, 0.5f,-0.5f}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}, 0, 0}, // 22 back top right
                {{ 0.5f, 0.5f, 0.5f}, {1.0f, 0.0f, 1.0f}, {1.0f, 1.0f}, 0, 0}, // 23 front top right
            };
            indices =  {
                 0,  1,  2,  1,  3,  2, // Front face
                 4,  5,  6,  5,  7,  6, // Back face
                 8,  9, 10,  9, 11, 10, // Top face
                12, 13, 14, 13, 15, 14, // Bottom face
                16, 17, 18, 17, 19, 18, // Left face
                20, 21, 22, 21, 23, 22  // Right face  
            };
        }
    };
}

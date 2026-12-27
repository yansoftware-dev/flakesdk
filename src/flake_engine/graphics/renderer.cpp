#include "renderer.h"

#include <iostream>
#include <algorithm>
#include <type_traits>
#include <array>

using namespace Flake;

void RenderServer::initialize()
{   // Enable depth_test.
    glEnable(GL_DEPTH_TEST);

    // Generate Buffers and Arrays.
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    // Binding and setting up data for buffers.
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, 10000, 0, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 10000, 0, GL_DYNAMIC_DRAW);

    // Inform OpenGL on how the data is made.
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Datatypes::Vertex), (void*)offsetof(Datatypes::Vertex, position));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Datatypes::Vertex), (void*)offsetof(Datatypes::Vertex, color_rgb));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Datatypes::Vertex), (void*)offsetof(Datatypes::Vertex, uv_position));
    glEnableVertexAttribArray(3);
    glVertexAttribIPointer(3, 1, GL_INT, sizeof(Datatypes::Vertex), reinterpret_cast<void*>(offsetof(Datatypes::Vertex, model_id)));
    glEnableVertexAttribArray(4);
    glVertexAttribIPointer(4, 1, GL_INT, sizeof(Datatypes::Vertex), reinterpret_cast<void*>(offsetof(Datatypes::Vertex, texture_id)));

    Flake::File default_vert_shader;
    Flake::File default_frag_shader;
    default_vert_shader.path = std::string("src/flake_engine/graphics/shaders/default_vertex_shader.glsl");
    default_frag_shader.path = std::string("src/flake_engine/graphics/shaders/default_fragment_shader.glsl");

    m_default_shader.vertex_shader_file = default_vert_shader;
    m_default_shader.fragment_shader_file = default_frag_shader;

    //glGenTextures(1, &texture_array);

    m_default_shader.load();

    std::cout << "OpenGL: "
          << glGetString(GL_VERSION) << '\n';
    // ...
}

void RenderServer::setRenderMode(RenderMode mode)
{   
    if (mode == RenderMode::NORMAL) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    } else if (mode == RenderMode::WIREFRAME) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    } else {
        std::cout << "Non-existent render mode selected. --> Using RenderMode::NORMAL." << std::endl; 
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
}

void RenderServer::setCameraProjection(glm::mat4 projection) { m_camera_projection = projection; }

void RenderServer::setCameraTransform(glm::mat4 transform) { m_camera_transform = transform; }

void RenderServer::addToQueue(Datatypes::MeshObject& object) { m_render_queue.push_back(&object); }

void RenderServer::clear() { glClear( GL_COLOR_BUFFER_BIT ); }

void RenderServer::render()
{      
    glClear( GL_DEPTH_BUFFER_BIT );

    v_data.clear();
    e_data.clear();

    if (m_render_queue.empty()) { return; }

    std::vector<glm::mat4> model;
    glm::mat4 view, projection;

    uint32_t total_prev_vert_count = 0;
    uint32_t model_id = 0;
    std::vector<GLint> texture_index;
    
    for (auto* object : m_render_queue) {
        for (Datatypes::Vertex v : object->mesh.vertices) {
            v.model_id = model_id;

            if (object->material.texture.empty == false) {
                v.texture_id = object->material.texture.texture_id;
            }

            if (object->material.triplanar == true)
            {
                v.uv_position.x *= object->scale.x;
                v.uv_position.y *= object->scale.y;

                v.uv_position.x *= object->material.uv_scale.x;
                v.uv_position.y *= object->material.uv_scale.y;

                v.uv_position.x += object->material.uv_offset.x;
                v.uv_position.y += object->material.uv_offset.y;
            }

            v_data.push_back(v);
        }

        for (uint32_t e : object->mesh.indices) { 
            uint32_t edited_e = e + total_prev_vert_count;
            e_data.push_back(edited_e);
        }

        if (object->material.texture.empty == false)
        {
            glActiveTexture(object->material.texture.texture_id);
            glBindTexture(GL_TEXTURE_2D_ARRAY, object->material.texture.texture_id);
            //texture_index.push_back(object->material.texture.texture_id);
            //- Texture Filter
            if (object->material.texture.filter == Datatypes::ImageFilter::LINEAR) {
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            } else if (object->material.texture.filter == Datatypes::ImageFilter::NEAREST) {
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
            } else {
                std::cout << "Invalid Image Filter entered! Using default. (LINEAR)" << std::endl;
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            }
            //- Repeat Mode
            if (object->material.texture.repeat_mode == Datatypes::ImageRepeatMode::REPEAT) {
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
            } else if (object->material.texture.repeat_mode == Datatypes::ImageRepeatMode::MIRRORED_REPEAT) {
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
            } else if (object->material.texture.repeat_mode == Datatypes::ImageRepeatMode::CLAMP_TO_EDGE) {
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            } else {
                std::cout << "Invalid Image Repeat Mode entered! Using default. (REPEAT)" << std::endl;
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_REPEAT);
                glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_REPEAT);
            }
            glTexImage2D(GL_TEXTURE_2D_ARRAY, 0, GL_RGBA, object->material.texture.width, object->material.texture.height, 0 , GL_RGBA, GL_UNSIGNED_BYTE, object->material.texture.getData());
            glGenerateMipmap(GL_TEXTURE_2D_ARRAY);
            glBindTexture(GL_TEXTURE_2D_ARRAY, object->material.texture.getGlTexture());

            texture_index.push_back((GLint)object->material.texture.getGlTexture());
        }   
        
        model.push_back(object->getTransform());

        total_prev_vert_count += (uint32_t)object->mesh.vertices.size();
        model_id++;
    }

    view = m_camera_transform;
    projection = m_camera_projection;

    m_default_shader.use();

    int modelLoc = glGetUniformLocation(m_default_shader.ID, "model[0]");
    glUniformMatrix4fv(modelLoc, (GLuint)model.size(), GL_FALSE, glm::value_ptr(model.front()));
    int viewLoc = glGetUniformLocation(m_default_shader.ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    int projectionLoc = glGetUniformLocation(m_default_shader.ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    int textureLoc = glGetUniformLocation(m_default_shader.ID, "tex[0]");
    if (textureLoc != -1)
        glUniform1iv(textureLoc, static_cast<GLsizei>(texture_index.size()), texture_index.data());

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, v_data.size() * sizeof(Datatypes::Vertex), (void*)v_data.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, e_data.size() * sizeof(uint32_t), (void*)e_data.data(), GL_DYNAMIC_DRAW);

    //glDrawArrays(GL_TRIANGLES, 0, (GLuint)v_data.size());
    glDrawElements(GL_TRIANGLES, (GLuint)e_data.size(), GL_UNSIGNED_INT, nullptr);
}

#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <stb_image.h>

#include <glad/gl.h>

#include <utility>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

#include "core/shader.hpp"
#include "object/transform.hpp"

#include "texture/atlas.hpp"

class Quad {
public:
    Quad(const std::string& texturePath);
    ~Quad();

    Transform transform;

    Quad(const Quad&) = delete;
    Quad& operator=(const Quad&) = delete;

    Quad(Quad&& other) noexcept;
    Quad& operator=(Quad&& other) noexcept;

    void setTexture(const std::string& path);
    void setPosition(glm::vec3 pos) { transform.position = pos; }
    void setScale(glm::vec3 sc) { transform.scale = sc; setTexture(texturePath); }

    glm::mat4 getModelMatrix() const;

    void render(Shader& shader);
private:
    AtlasTexture atlasTexture;

    std::string texturePath;

    Transform prevTransform;

    bool texInit = false;

    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;

    float vertices[20] = {
        0.0f, 0.0f, 0.0f,   0.0f, 0.0f,
        1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,   1.0f, 1.0f,
        0.0f, 1.0f, 0.0f,   0.0f, 1.0f
    };

    unsigned int indices[6] = {
        0, 1, 2,
        2, 3, 0
    };

    void uploadGeometry();
};

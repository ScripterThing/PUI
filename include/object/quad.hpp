#pragma once

#include <stb_image.h>

#include <glad/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "core/texture.hpp"
#include "core/shader.hpp"
#include "object/transform.hpp"

class Quad {
public:
    Quad(const std::string& texturePath);
    ~Quad();

    Transform transform{glm::vec3(100.0f, 100.0f, 0.0f), glm::vec3(150.0f, 150.0f, 0.0f)};

    Quad(const Quad&) = delete;
    Quad& operator=(const Quad&) = delete;

    Quad(Quad&& other) noexcept;
    Quad& operator=(Quad&& other) noexcept;

    glm::mat4 getModelMatrix() const;

    void render(Shader& shader) const;
private:
    Texture texture;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;

    float vertices[20] = {
        0.0f, 0.0f, 0.0f,  0.0f, 0.0f,
        1.0f, 0.0f, 0.0f,   1.0f, 0.0f,
        1.0f, 1.0f, 0.0f,    1.0f, 1.0f,
        0.0f, 1.0f, 0.0f,   0.0f, 1.0f
    };

    unsigned int indices[6] = {
        0, 1, 2,
        2, 3, 0
    };
};
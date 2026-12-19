#include "object/quad.hpp"

Quad::Quad(const std::string& texturePath) {
    atlasTexture = AtlasManager::getInstance().texture(texturePath);

    float vertices[20] = {
        0.0f, 0.0f, 0.0f,  atlasTexture.u0, atlasTexture.v0,
        1.0f, 0.0f, 0.0f,   atlasTexture.u1, atlasTexture.v0,
        1.0f, 1.0f, 0.0f,    atlasTexture.u1, atlasTexture.v1,
        0.0f, 1.0f, 0.0f,   atlasTexture.u0, atlasTexture.v1
    };

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        5 * sizeof(float),
        (void*) 0
    );

    glEnableVertexAttribArray(0);

    glVertexAttribPointer(
        1,
        2,
        GL_FLOAT,
        GL_FALSE,
        5 * sizeof(float),
        (void*)(3 * sizeof(float))
    );

    glEnableVertexAttribArray(1);
}

void Quad::render(Shader& shader) const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

glm::mat4 Quad::getModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);

    model = glm::translate(
        model,
        transform.position
    );

    model = glm::scale(
        model,
        transform.scale
    );

    return model;
}

Quad::~Quad() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

Quad::Quad(Quad&& other) noexcept
    : VAO(other.VAO), VBO(other.VBO) {

    other.VAO = 0;
    other.VBO = 0;
}

Quad& Quad::operator=(Quad&& other) noexcept {
    if (this != &other) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);

        VAO = other.VAO;
        VBO = other.VBO;

        other.VAO = 0;
        other.VBO = 0;
    }

    return *this;
}
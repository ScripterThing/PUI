#include "object/quad.hpp"

Quad::Quad(const std::string& texturePath) {
    this->texturePath = texturePath;

    uploadGeometry();
    setTexture(texturePath);
}

void Quad::setTexture(const std::string& path) {
    if(!path.compare(texturePath))
        atlasTexture = AtlasManager::getInstance().texture(path);

    float repeatX = transform.scale.x / 256.0f;
    float repeatY = transform.scale.y / 256.0f;

    float u0 = atlasTexture.u0;
    float v0 = atlasTexture.v0;
    float u1 = path == "MISSING" ? repeatX : atlasTexture.u1;
    float v1 = path == "MISSING" ? repeatY : atlasTexture.v1;

    float newVertices[20] = {
        0.0f, 0.0f, 0.0f,   u0, v0,
        1.0f, 0.0f, 0.0f,   u1, v0,
        1.0f, 1.0f, 0.0f,   u1, v1,
        0.0f, 1.0f, 0.0f,   u0, v1
    };

    std::copy(newVertices, newVertices + 20, vertices);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferSubData(
        GL_ARRAY_BUFFER,
        0,
        sizeof(vertices),
        vertices
    );
}

void Quad::uploadGeometry() {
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

void Quad::render() {
    if(glm::all(glm::equal(prevTransform.position, transform.position)) || glm::all(glm::equal(prevTransform.scale, transform.scale))) {
        setTexture(texturePath);
    }
    prevTransform.position.x = transform.position.x;
    prevTransform.position.y = transform.position.y;
    prevTransform.scale.x = transform.scale.x;
    prevTransform.scale.y = transform.scale.y;

    if(texturePath == "MISSING" || texturePath == "BLANK") {
        glBindTexture(GL_TEXTURE_2D, texturePath == "MISSING" ? AtlasManager::getInstance().getMissingTexture() : AtlasManager::getInstance().getBlankTexture());
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
        glBindTexture(GL_TEXTURE_2D, AtlasManager::getInstance().getAtlasTexture());
        return;
    }

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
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
    glDeleteBuffers(1, &EBO);
}

Quad::Quad(Quad&& other) noexcept
    : atlasTexture(std::move(other.atlasTexture)),
      texturePath(std::move(other.texturePath)),
      texInit(other.texInit),
      VAO(other.VAO),
      VBO(other.VBO),
      EBO(other.EBO)
{
    std::copy(
        std::begin(other.vertices),
        std::end(other.vertices),
        std::begin(vertices)
    );

    std::copy(
        std::begin(other.indices),
        std::end(other.indices),
        std::begin(indices)
    );

    transform = other.transform;

    other.VAO = 0;
    other.VBO = 0;
    other.EBO = 0;
}

Quad& Quad::operator=(Quad&& other) noexcept {
    if (this != &other) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);

        transform = other.transform;

        atlasTexture = std::move(other.atlasTexture);
        texturePath = std::move(other.texturePath);
        texInit = other.texInit;

        VAO = other.VAO;
        VBO = other.VBO;
        EBO = other.EBO;

        std::copy(
            std::begin(other.vertices),
            std::end(other.vertices),
            std::begin(vertices)
        );

        std::copy(
            std::begin(other.indices),
            std::end(other.indices),
            std::begin(indices)
        );

        other.VAO = 0;
        other.VBO = 0;
        other.EBO = 0;
    }

    return *this;
}
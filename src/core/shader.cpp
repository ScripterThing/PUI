#include "core/shader.hpp"

Shader::Shader(const std::string& name) {
    this->name = name;
}

void Shader::init() {
    std::string vertexShaderFile = ReadFile("resources/shaders/" + name + ".vert");
    std::string fragmentShaderFile = ReadFile("resources/shaders/" + name + ".frag");

    unsigned int vertexShader = createShader(GL_VERTEX_SHADER, vertexShaderFile);
    unsigned int fragmentShader = createShader(GL_FRAGMENT_SHADER, fragmentShaderFile);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

void Shader::setInt(const std::string& name, const int val) {
    int location = glGetUniformLocation(shaderProgram, name.c_str());

    glUniform1i(location, val);
}

void Shader::setVec3(const std::string& name, const glm::vec3& vec) {
    int location = glGetUniformLocation(shaderProgram, name.c_str());

    glUniform3f(location, vec.x, vec.y, vec.z);
}

void Shader::setMat4(const std::string& name, const glm::mat4& matrix) {
    int location = glGetUniformLocation(shaderProgram, name.c_str());

    glUniformMatrix4fv(
        location,
        1,
        GL_FALSE,
        glm::value_ptr(matrix)
    );
}

Shader::~Shader() {
    glDeleteProgram(shaderProgram);
}
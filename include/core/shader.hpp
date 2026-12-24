#pragma once

#include <iostream>
#include <string>

#include <glad/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "util/futils.hpp"

class Shader {
public:
    Shader(const std::string& name);
    ~Shader();

    void init();

    void setInt(const std::string& name, const int val);
    void setVec3(const std::string& name, const glm::vec3& vec);
    void setMat4(const std::string& name, const glm::mat4& matrix);

    void use() { glUseProgram(this->shaderProgram); }
    unsigned int getProgram() const { return shaderProgram; }
private:
    unsigned int shaderProgram;

    std::string name;

    unsigned int createShader(unsigned int type, std::string& source) {
        const char* shaderSource = source.c_str();

        unsigned int shader = glCreateShader(type);

        glShaderSource(shader, 1, &shaderSource, nullptr);
        glCompileShader(shader);

        int success;
        char infoLog[512];

        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            glGetShaderInfoLog(
                shader,
                512,
                nullptr,
                infoLog
            );

            const char* n = (type == GL_VERTEX_SHADER) ? "Vertex" : "Fragment";

            std::cerr << n << " shader compilation failed:\n"
                    << infoLog << '\n';
        }

        return shader;
    }
};
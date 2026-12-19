#pragma once

#include <glad/gl.h>

#include <iostream>
#include <string>

#include <stb_image.h>

class Texture {
public:
    Texture(const std::string path);
    ~Texture();

    void init();

    void use() const { glBindTexture(GL_TEXTURE_2D, texture); }

    const std::string& getPath() const { return path; }
    unsigned int getTexId() const { return texture; }
private:
    unsigned int texture;

    const std::string path;
};
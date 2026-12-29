#pragma once

#include <glad/gl.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>
#include <map>

#include "core/shader.hpp"
#include "util/futils.hpp"

#include <ft2build.h>
#include FT_FREETYPE_H

struct Character {
    unsigned int textureID;
    glm::ivec2 size;
    glm::ivec2 bearing;
    unsigned int advance;
};

class Font {
public:
    Font(const std::string& filePath);
    ~Font();

    const int faceHeight = 48;

    void init();

    unsigned int getVAO() { return VAO; }
    unsigned int getVBO() { return VBO; }

    std::map<char, Character> getCharacters() const { return characters; }
private:
    FT_Library ft;
    FT_Face face;

    unsigned int VAO, VBO;

    std::map<char, Character> characters;
};

class TextManager {
public:
    static TextManager& getInstance() {
        static TextManager instance;
        return instance;
    }

    void init();

    void setProjection(glm::mat4 matrix) { projection = matrix; }

    void renderCenteredText(int x, int y, int centerX, float scale, const std::string& text);
    void renderText(int x, int y, float scale, const std::string& text);

    void setActiveFont(const std::string& name) { activeFont = &fonts.at(name); }

    Font& getFont(std::string& name) { return fonts.at(name); }

    static float getWidth(const std::string& text, float scale);
    static void setFont(const std::string& name) { getInstance().setActiveFont(name); }

private:
    TextManager();
    ~TextManager();

    TextManager(const TextManager&) = delete;
    TextManager& operator=(const TextManager&) = delete;

    glm::mat4 projection;

    Shader fontShader;

    Font* activeFont;

    std::map<std::string, Font> fonts;
};

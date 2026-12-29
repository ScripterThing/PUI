#include "gui/font.hpp"

Font::Font(const std::string& filePath) {
    if(FT_Init_FreeType(&ft)) {
            std::cerr << "Could not init Freetype library" << std::endl;
            std::exit(-1);
            return;
    }

    if(FT_New_Face(ft, filePath.c_str(), 0, &face)) {
        std::cerr << "Failed to load font: '" << filePath << "'" << std::endl;
        std::exit(-1);
        return;
    }

    FT_Set_Pixel_Sizes(face, 0, faceHeight);
}

void Font::init() {
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(
        0,
        4,
        GL_FLOAT,
        GL_FALSE,
        4 * sizeof(float),
        0
    );
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glActiveTexture(GL_TEXTURE1);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for(unsigned char c = 0; c < 128; c++) {
        if(FT_Load_Char(face, c, FT_LOAD_RENDER)) {
            std::cerr << "Failed to load Glyph" << std::endl;
            std::exit(-1);
            return;
        }

        unsigned int texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            face->glyph->bitmap.width,
            face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            face->glyph->bitmap.buffer
        );

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character character = {
            texture,
            glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
            glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
            (unsigned int)face->glyph->advance.x
        };
        characters.insert(std::pair<char, Character>(c, character));
    }

    FT_Done_Face(face);
    FT_Done_FreeType(ft);
    
    glActiveTexture(GL_TEXTURE0);
}

Font::~Font() {

}

TextManager::TextManager() : fontShader("font") {
    std::vector<fs::path> fontFiles = GetFiles("resources/fonts", { ".ttf" });

    for(fs::path path : fontFiles) {
        std::string name = path.stem().string();

        fonts.insert({name, Font(path.string())});
    }
}

void TextManager::init() {
    fontShader.init();

    for(auto& [name, font] : fonts) {
        font.init();
    }
}

float TextManager::getWidth(const std::string& text, float scale) {
    float w = 0;
    std::string::const_iterator c;
    for(c = text.begin(); c != text.end(); c++) {
        Character ch = getInstance().activeFont->getCharacters()[*c];
        w += (ch.advance >> 6) * scale;
    }
    return w;
}

void TextManager::renderCenteredText(int x, int y, int centerX, float scale, const std::string& text) {
    float w = getWidth(text, scale);

    int newX = centerX - static_cast<int>(w / 2.0f);

    renderText(newX, y, scale, text);
}

void TextManager::renderText(int x, int y, float scale, const std::string& text) {
    int currProgram;
    glGetIntegerv(GL_CURRENT_PROGRAM, &currProgram);

    float yo = activeFont->faceHeight * scale;

    fontShader.use();
    fontShader.setMat4("projection", projection);
    fontShader.setInt("text", 1);
    fontShader.setVec3("textColor", glm::vec3(1.0f));
    
    glActiveTexture(GL_TEXTURE1);

    glBindVertexArray(activeFont->getVAO());

    std::string::const_iterator c;
    for(c = text.begin(); c != text.end(); c++) {
        Character ch = activeFont->getCharacters()[*c];

        float xpos = x + ch.bearing.x * scale;
        float ypos = (y - ch.bearing.y * scale) + yo;

        float w = ch.size.x * scale;
        float h = ch.size.y * scale;

        float vertices[6][4] = {
            { xpos, ypos, 0.0f, 0.0f },
            { xpos + w, ypos, 1.0f, 0.0f },
            { xpos + w, ypos + h, 1.0f, 1.0f },

            { xpos + w, ypos + h, 1.0f, 1.0f },
            { xpos, ypos + h, 0.0f, 1.0f },
            { xpos, ypos, 0.0f, 0.0f }
        };
        
        glBindTexture(GL_TEXTURE_2D, ch.textureID);

        glBindBuffer(GL_ARRAY_BUFFER, activeFont->getVBO());
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices); 
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        glDrawArrays(GL_TRIANGLES, 0, 6);

        x += (ch.advance >> 6) * scale;
    }
    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);

    glActiveTexture(GL_TEXTURE0);

    glUseProgram(currProgram);
}

TextManager::~TextManager() {

}

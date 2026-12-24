#pragma once

#include "gui/element.hpp"

class Panel : public GuiElement {
public:
    Panel(glm::ivec3 color, const std::string& texture = "BLANK") : GuiElement(color, texture) {
        
    }

private:
    
};

class Button : public GuiElement {
public:
    Button(glm::ivec3 color, std::string text, const std::string& texture = "BLANK") : GuiElement(color, texture) {
        bgColor = color;
        this->text = text;
    }

    void update(int mX, int mY) override;

    void render() override;
protected:
    glm::ivec3 bgColor;

    std::string text;

    int margin = 2;

    void click(int mX, int mY) override;
};
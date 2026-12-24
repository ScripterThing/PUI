#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>

#include "object/quad.hpp"
#include "gui/font.hpp"

struct UiTransform {
    glm::ivec2 position;
    glm::ivec2 size;

    int top() { return position.y; }
    int left() { return position.x; }
    int right() { return position.x + size.x; }
    int bottom() { return position.y + size.y; }

    int centerX() { return position.x + (size.x / 2); }
    int centerY() { return position.y + (size.y / 2); }
};

class GuiElement {
public:
    GuiElement(glm::ivec3 color, const std::string& texture = "BLANK");
    ~GuiElement();

    GuiElement(const GuiElement&) = delete;
    GuiElement& operator=(const GuiElement&) = delete;

    GuiElement(GuiElement&& other) noexcept = default;
    GuiElement& operator=(GuiElement&& other) noexcept = default;

    UiTransform transform;
    glm::ivec3 color;

    virtual void update(int mX, int mY);

    void processClick(int mX, int mY, int button);

    virtual void render();

    void setTexture(const std::string& texture) { quad.setTexture(texture); }

    glm::mat4 getModelMatrix() const;

protected:
    Quad quad;

    bool hovered;

    virtual void hover(int mX, int mY) {}
    virtual void click(int mX, int mY) {}
};
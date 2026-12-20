#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>

#include "object/quad.hpp"

struct UiTransform {
    glm::ivec2 position;
    glm::ivec2 size;
};

class GuiElement {
public:
    GuiElement(glm::vec3 color, const std::string& texture = "BLANK");
    ~GuiElement();

    GuiElement(const GuiElement&) = delete;
    GuiElement& operator=(const GuiElement&) = delete;

    GuiElement(GuiElement&& other) noexcept = default;
    GuiElement& operator=(GuiElement&& other) noexcept = default;

    UiTransform transform;
    glm::vec3 color;

    void render();

    void setTexture(const std::string& texture) { quad.setTexture(texture); }

    glm::mat4 getModelMatrix() const;

private:
    Quad quad;
};
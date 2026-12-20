#include "gui/element.hpp"

GuiElement::GuiElement(glm::vec3 color, const std::string& texture) : quad(texture) {
    this->color = color;
}

GuiElement::~GuiElement() = default;

void GuiElement::render() {
    quad.transform.position.x = transform.position.x;
    quad.transform.position.y = transform.position.y;

    quad.transform.scale.x = transform.size.x;
    quad.transform.scale.y = transform.size.y;

    quad.render();
}

glm::mat4 GuiElement::getModelMatrix() const {
    glm::mat4 model = glm::mat4(1.0f);

    model = glm::translate(
        model,
        glm::vec3(transform.position.x, transform.position.y, 0)
    );

    model = glm::scale(
        model,
        glm::vec3(transform.size.x, transform.size.y, 0)
    );

    return model;
}
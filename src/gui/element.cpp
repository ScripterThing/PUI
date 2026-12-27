#include "gui/element.hpp"

#include <GLFW/glfw3.h>

GuiElement::GuiElement(glm::ivec3 color, const std::string& texture) {
    this->quad = new Quad(texture);

    this->color = color;
    this->transform.offset = glm::ivec2(0);
}

GuiElement::~GuiElement() {
    delete quad;
}

void GuiElement::render(Shader& shader) {
    quad->transform.position.x = transform.screenPos().x;
    quad->transform.position.y = transform.screenPos().y;

    quad->transform.scale.x = transform.size.x;
    quad->transform.scale.y = transform.size.y;

    shader.setMat4("u_model", getModelMatrix());
    shader.setVec3("color", glm::vec3((float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f));

    quad->render();
}

void GuiElement::update(int mX, int mY) {
    if(mX <= transform.right() && mY <= transform.bottom() && mX >= transform.left() && mY >= transform.top()) {
        if(!hovered)
            hover(mX, mY);

        hovered = true;
    }
    else {
        if(hovered)
           hoverLeft(mX, mY); 

        hovered = false;
    }
}

void GuiElement::processClick(int mX, int mY, int button) {
    if(hovered && button == GLFW_MOUSE_BUTTON_LEFT)
        click(mX, mY);
}

glm::mat4 GuiElement::getModelMatrix() const {
   return quad->getModelMatrix(); 
}

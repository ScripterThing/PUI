#include "core/screen.hpp"
#include "gui/element.hpp"

#include <GLFW/glfw3.h>

GuiElement::GuiElement(glm::ivec3 color, const std::string& texture) : quad(texture) {
    this->color = color;
    this->transform.offset = glm::ivec2(0);
    this->texturePath = texture;
}

GuiElement::~GuiElement() = default;

void GuiElement::parentUpdated() {
    if(parent) {
        transform.offset = parent->transform.screenPos();
        quad.setPosition(glm::vec3(transform.screenPos().x, transform.screenPos().y, 0.0f));
    }
}

void GuiElement::childUpdated() {
    if(parent)
        parent->childUpdated();
}

void GuiElement::setPosition(int x, int y, bool report) {
    glm::ivec2 offset = glm::ivec2(0);
    if(parent)
        offset = parent->transform.screenPos();

    transform.position = glm::ivec2(x, y);
    transform.offset = offset;
    quad.setPosition(glm::vec3(transform.screenPos().x, transform.screenPos().y, 0.0f));

    if(report)
        childUpdated();
}

void GuiElement::setSize(int w, int h, bool report) {
    transform.size = glm::ivec2(w, h);
    quad.setScale(glm::vec3(transform.size.x, transform.size.y, 0.0f));

    if(report)
        childUpdated();
}

void GuiElement::render(Shader& shader) {
    shader.use();

    shader.setMat4("u_model", getModelMatrix());
    if(texturePath != "MISSING")
        shader.setVec3("color", glm::vec3((float)color.r / 255.0f, (float)color.g / 255.0f, (float)color.b / 255.0f));
    else
        shader.setVec3("color", glm::vec3(1.0f));

    quad.render(shader);
}

void GuiElement::update(int mX, int mY) {
    if(horizontalAnchor == FULL_WIDTH) {
        int w;
        if(parent) {
            w = parent->transform.size.x;
        }
        else {
            w = Screen::getWidth(); 
        }
        transform.position.x = 0;
        transform.size.x = w;
    }
    if(verticalAnchor == FULL_HEIGHT) {
        int h;
        if(parent)
            h = parent->transform.size.y;
        else
            h = Screen::getHeight();
        transform.position.y = 0;
        transform.size.y = h;
    }

    quad.setPosition(glm::vec3(transform.screenPos().x, transform.screenPos().y, 0.0f));
    quad.setScale(glm::vec3(transform.size.x, transform.size.y, 0.0f));

    if(mX <= transform.right() && mY <= transform.bottom() && mX >= transform.left() && mY >= transform.top()) {
        if(!hovered)
            hover(mX, mY);

        hovered = true;
    }
    else {
        if(hovered) {
            hoverLeft(mX, mY);
        }
        
        hovered = false;
    }

    bool chHov = childrenHovered();
    if(chHov != childrenHover) {
        childrenHover = chHov;
        if(!childrenHover)
            hoverChildrenLeft(mX, mY);
    }
}

void GuiElement::hoverChildrenLeft(int mY, int mX) {
    UI::Schedule([this](){
        if(this->m_OnHoverChildrenLeft)
            this->m_OnHoverChildrenLeft(*this);
    }, 50);
}

void GuiElement::hoverLeft(int mX, int mY) {
    UI::Schedule([this](){
        if(this->m_OnHoverLeft)
            this->m_OnHoverLeft(*this);
    }, 50);
}

void GuiElement::processClick(int mX, int mY, int button) {
    if((hovered || childrenHover) && button == GLFW_MOUSE_BUTTON_LEFT)
        click(mX, mY);
}

glm::mat4 GuiElement::getModelMatrix() const {
   return quad.getModelMatrix(); 
}

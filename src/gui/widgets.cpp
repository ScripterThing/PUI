#include "gui/widgets.hpp"
#include "GLFW/glfw3.h"

void Panel::update(int mX, int mY) {
    GuiElement::update(mX, mY);

    for(auto& element : elements) {
        if(!element->isActive())
            continue;

        element->transform.offset = transform.screenPos();
        element->update(mX, mY);
    }
}

void Panel::click(int mX, int mY) {
    for(auto& element : elements) {
        if(!element->isActive())
            continue;
        element->processClick(mX, mY, GLFW_MOUSE_BUTTON_LEFT);
    }
}

void Panel::render(Shader& shader) {
    GuiElement::render(shader);

    for(auto& element : elements) {
        if(!element->isActive())
            continue;

        element->render(shader);
    }
}

void Button::render(Shader& shader) {
    GuiElement::render(shader);

    TextManager::getInstance().renderCenteredText(
        transform.left() + margin, 
        transform.top() - margin, 
        transform.centerX(), 
        (transform.size.y / 48.0f) - ((float)margin / 48.0f), 
        text
    );
}

void Button::update(int mX, int mY) {
    GuiElement::update(mX, mY);

    if(hovered) {
        color.r = bgColor.r + 50;
        color.g = bgColor.g + 50;
        color.b = bgColor.b + 50;
    }
    else {
        color.r = bgColor.r;
        color.g = bgColor.g;
        color.b = bgColor.b;
    }
}

#include "gui/widgets.hpp"
#include "GLFW/glfw3.h"

void Panel::setPosition(int x, int y) {
    GuiElement::setPosition(x, y);
    informChildrenOfUpdate();
}

void Panel::setSize(int w, int h) {
    GuiElement::setSize(w, h);
    informChildrenOfUpdate();
}

void Panel::informChildrenOfUpdate() {
   for(auto& element : elements) {
        element->parentUpdated();
   }
}

void Panel::update(int mX, int mY) {
    GuiElement::update(mX, mY);

    int height = margin;
    int width = margin;
    for(auto& element : elements) {
        if(adaptiveHeight) {
            height += element->transform.size.y + margin;
        }
        if(adaptiveWidth)
            width += element->transform.size.x + margin;

        if(!element->isActive())
            continue;

        element->transform.offset = transform.screenPos();
        element->update(mX, mY);
    }

    if(adaptiveHeight && height != transform.size.y)
        setSize(transform.size.x, height);
    if(adaptiveWidth && width != transform.size.x)
        setSize(width, transform.size.y);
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

void ButtonStack::setPosition(int x, int y) {
    GuiElement::setPosition(x, y);
    informChildrenOfUpdate();
}

void ButtonStack::setSize(int w, int h) {
    GuiElement::setSize(w, h);
    informChildrenOfUpdate();
}

void ButtonStack::update(int mX, int mY) {
    GuiElement::update(mX, mY);

    int height = margin;
    for(auto& button : buttons) {
        height += button->transform.size.y + margin;

        if(!button->isActive())
            continue;

        button->transform.offset = transform.screenPos();
        button->update(mX, mY);
    }

    setSize(transform.size.x, height);
}

void ButtonStack::click(int mX, int mY) {
    for(auto& button : buttons) {
        if(!button->isActive())
            continue;
        button->processClick(mX, mY, GLFW_MOUSE_BUTTON_LEFT);
    }
}

void ButtonStack::render(Shader &shader) {
    GuiElement::render(shader);

    for(auto& button : buttons) {
        if(!button->isActive())
            continue;
        button->render(shader);
    }
}

void ButtonStack::informChildrenOfUpdate() {
    for(auto& button : buttons)
        button->parentUpdated();
}

void Button::render(Shader& shader) {
    GuiElement::render(shader);

    if(centered)
        TextManager::getInstance().renderCenteredText(
            transform.left() + margin, 
            transform.top() - margin, 
            transform.centerX(), 
            (transform.size.y / 48.0f) - ((float)margin / 48.0f), 
            text
        );
    else
        TextManager::getInstance().renderText(
            transform.left() + margin,
            transform.top() - margin,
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

#include "gui/widgets.hpp"
#include "GLFW/glfw3.h"
#include "gui/element.hpp"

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

void Panel::childUpdated() {
    GuiElement::childUpdated();

    int maxHeight = margin;
    int maxWidth = margin;
    for(auto& element : elements) {
        if(element->getSizeContribution() == SizeContribution::Exclude)
            continue;

        if(adaptiveHeight && element->transform.relBottom() > maxHeight) {
            maxHeight = element->transform.relBottom() + margin;
        }
        if(adaptiveWidth && element->transform.relRight() > maxWidth)
            maxWidth = element->transform.relRight() + margin;
    }

    if(adaptiveHeight && maxHeight != transform.size.y)
        setSize(transform.size.x, maxHeight);
    if(adaptiveWidth && maxWidth != transform.size.x)
        setSize(maxWidth, transform.size.y); 
}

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

bool Panel::childrenHovered() {
    bool hov = hovered;

    for(auto& element : elements) {
        if(!element->isActive())
            continue;
        if(element->areChildrenHovered()) {
            hov = true;
            break;
        }
    }

    return hov;
}

void ButtonStack::update(int mX, int mY) {
    Panel::update(mX, mY);
}

void ButtonStack::render(Shader &shader) {
    for(auto& element : elements) {
        if(!element->isActive())
            continue;
        element->render(shader);
    }
}

Button& ButtonStack::addButton(const std::string& text, bool textCentered, std::function<void(GuiElement&)> onClick) {
    Button& button = addElement<Button>(buttonColor, text);
    button.setPosition(margin, ((elements.size() - 1) * buttonHeight) + (elements.size() * margin));
    button.setSize(transform.size.x - margin * 2, buttonHeight);
    button.setBgColor(buttonColor);
    button.setOnClick(onClick);
    button.setTextCentered(textCentered);

    return button;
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

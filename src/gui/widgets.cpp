#include "gui/widgets.hpp"

void Button::render() {
    GuiElement::render();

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

void Button::click(int mX, int mY) {
    std::cout << "Pressed" << std::endl;
}
#include "gui/widgets.hpp"
#include "GLFW/glfw3.h"
#include "gui/element.hpp"

void Panel::setPosition(int x, int y, bool report) {
    GuiElement::setPosition(x, y, report);
    informChildrenOfUpdate();
}

void Panel::setSize(int w, int h, bool report) {
    GuiElement::setSize(w, h, report);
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
        setSize(transform.size.x, maxHeight, false);
    if(adaptiveWidth && maxWidth != transform.size.x)
        setSize(maxWidth, transform.size.y, false); 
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

void ButtonStack::render(Shader &shader) {
    for(auto& element : elements) {
        if(!element->isActive())
            continue;
        element->render(shader);
    }
}

Button& ButtonStack::addButton(const std::string& text, bool textCentered, std::function<void(GuiElement&)> onClick) {
    Button& button = addElement<Button>(buttonColor, text);

    int pY = maxSize + margin;

    button.setPosition(margin, pY, false);
    button.setSize(50, buttonHeight, false);
    button.setBgColor(buttonColor);
    button.setOnClick(onClick);
    button.setTextCentered(textCentered);
    button.setWidthAdaptive(true);

    maxSize = pY + buttonHeight;

    button.setSize(button.getTextWidth(), buttonHeight);

    return button;
}

Button& HorizontalButtonStack::addButton(const std::string &text, bool textCentered, std::function<void (GuiElement &)> onClick) {
    Button& button = addElement<Button>(buttonColor, text);

    int pX = maxSize + margin;

    button.setMargin(4);
    button.setPosition(pX, margin, false);
    button.setSize(50, buttonHeight, false);
    button.setBgColor(buttonColor);
    button.setOnClick(onClick);
    button.setTextCentered(textCentered);
    button.setWidthAdaptive(false);

    maxSize = pX + button.getTextWidth() + button.getMargin();

    button.setSize(button.getTextWidth() + button.getMargin(), buttonHeight);

    return button;
}

void Button::parentUpdated() {
    if(adaptiveWidth) {
        int w = ((parent->transform.size.x - transform.position.x) + margin) - parent->getMargin();
        setSize(w, transform.size.y, false);
    }
}

int Button::getTextWidth() {
    float sc = (transform.size.y / 48.0f) - ((float)margin / 48.0f);
    float w = TextManager::getWidth(this->text, sc);

    return (int)w;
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

Panel& MenuBar::addContentPanel(const std::string& name) {
    Panel& p =  addElement<Panel>(color.r - 10, color.g - 10, color.b - 10);
    p.setPosition(0, 0);
    p.setSize(100, 100);
    p.setMargin(margin);
    p.setSizeAdaptive(true);
    p.setActive(false);

    p.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* pPtr = &p;
    
    Button& b = stack->addButton(name, true, [pPtr, this](GuiElement& self){
        pPtr->setActive(true);
        pPtr->setPosition(self.transform.position.x, this->transform.size.y);
    });
    b.setOnHoverLeft([pPtr](GuiElement& self){
        if(!pPtr->areChildrenHovered())
            pPtr->setActive(false);
    });

    return p;
}

void MenuBar::setupButtonStack() {
    HorizontalButtonStack& b = addElement<HorizontalButtonStack>(buttonColor);
    b.setPosition(0, 0);
    b.setSize(0, transform.size.y);
    b.setMargin(margin);

    stack = &b;
}

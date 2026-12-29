#pragma once

#include "gui/element.hpp"
#include <functional>
#include <utility>
#include <type_traits>
#include <memory>

class Panel : public GuiElement {
public:
    Panel(glm::ivec3 color, const std::string& texture = "BLANK") : GuiElement(color, texture) {
                
    }

    template<typename T, typename... Args>
        requires std::derived_from<T, GuiElement>
    T& addElement(Args&&... args) {
        auto element = std::make_unique<T>(std::forward<Args>(args)...);

        T& reference = *element;
        elements.push_back(std::move(element));
        reference.setParent(this);
        reference.childUpdated();

        return reference;
    }
    
    void setPosition(int x, int y, bool report = true) override;
    void setSize(int w, int h, bool report = true) override;

    void childUpdated() override;

    void setMargin(int m) { margin = m; }
    void setHeightAdaptive(bool bl) { adaptiveHeight = bl; }
    void setWidthAdaptive(bool bl) { adaptiveWidth = bl; }
    void setSizeAdaptive(bool bl) { adaptiveHeight = bl; adaptiveWidth = bl; }

    void update(int mX, int mY) override;
    void render(Shader& shader) override;

    bool childrenHovered() override;

protected:
    std::vector<std::unique_ptr<GuiElement>> elements;

    bool adaptiveHeight = false; 
    bool adaptiveWidth = false;

    void informChildrenOfUpdate();

    void click(int mX, int mY) override;
};

class Button : public GuiElement {
public:
    Button(glm::ivec3 color, std::string text, const std::string& texture = "BLANK") : GuiElement(color, texture) {
        bgColor = color;
        this->text = text;
        this->setWidthAdaptive(true);
    }

    void setWidthAdaptive(bool bl) { adaptiveWidth = bl; childUpdated(); }

    void setBgColor(glm::ivec3 col) { bgColor = col; }

    void setTextCentered(bool bl) { centered = bl; }

    void parentUpdated() override;

    void update(int mX, int mY) override;
    void render(Shader& shader) override;

    int getTextWidth();

protected:
    bool adaptiveWidth = false;

    glm::ivec3 bgColor;

    std::string text;

    bool centered = true;

    int margin = 2;
};


class ButtonStack : public Panel {
public:
    ButtonStack(glm::ivec3 color) : Panel(glm::ivec3(0), "BLANK") {
        this->buttonColor = color;
        setHeightAdaptive(true);
        setWidthAdaptive(true);
    }

    Button& addButton(const std::string& text, bool textCentered, std::function<void(GuiElement&)> onClick);

    void setButtonColor(int r, int g, int b) { buttonColor = glm::ivec3(r, g, b); }
    void setButtonHeight(int h) { buttonHeight = h; }

    void update(int mX, int mY) override;
    void render(Shader& shader) override;

protected:
    int buttonHeight = 20;
    glm::ivec3 buttonColor = glm::ivec3(0);
};

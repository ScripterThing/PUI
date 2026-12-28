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

        return reference;
    }
    
    void setPosition(int x, int y) override;
    void setSize(int w, int h) override;

    void setMargin(int m) { margin = m; }
    void setHeightAdaptive(bool bl) { adaptiveHeight = bl; }
    void setWidthAdaptive(bool bl) { adaptiveWidth = bl; }

    void update(int mX, int mY) override;
    void render(Shader& shader) override;

private:
    std::vector<std::unique_ptr<GuiElement>> elements;

    int margin = 0;

    bool adaptiveHeight = false; 
    bool adaptiveWidth = false;

    void informChildrenOfUpdate();

protected:
    void click(int mX, int mY) override;
};

class Button : public GuiElement {
public:
    Button(glm::ivec3 color, std::string text, const std::string& texture = "BLANK") : GuiElement(color, texture) {
        bgColor = color;
        this->text = text;
    }

    void setBgColor(glm::ivec3 col) { bgColor = col; }

    void setTextCentered(bool bl) { centered = bl; }

    void update(int mX, int mY) override;

    void render(Shader& shader) override;
protected:
    glm::ivec3 bgColor;

    std::string text;

    bool centered = true;

    int margin = 2;
};


class ButtonStack : public GuiElement {
public:
    ButtonStack(glm::ivec3 color) : GuiElement(glm::ivec3(0), "BLANK") {
        this->buttonColor = color;
    }

    Button& addButton(const std::string& text, bool textCentered, std::function<void()> onClick) {
        std::unique_ptr<Button> button = std::make_unique<Button>(buttonColor, text);
        button->setParent(this);
        button->setPosition(margin, margin + (buttons.size() * buttonHeight) + (margin * buttons.size()));
        button->setSize(transform.size.x - margin * 2, buttonHeight);
        button->setBgColor(buttonColor);
        button->setOnClick(onClick);
        button->setTextCentered(textCentered);

        Button& reference = *button;
        buttons.push_back(std::move(button));

        return reference;
    }

    void setButtonColor(int r, int g, int b) { buttonColor = glm::ivec3(r, g, b); }
    void setMargin(int m) { margin = m; }
    void setButtonHeight(int h) { buttonHeight = h; }
    
    void setHeightAdaptive(bool bl) { adaptiveHeight = bl; }
    void setWidthAdaptive(bool bl) { adaptiveWidth = bl; }

    void setPosition(int x, int y) override;
    void setSize(int w, int h) override;

    void update(int mX, int mY) override;
    void render(Shader& shader) override;

private:
    std::vector<std::unique_ptr<Button>> buttons;

    bool adaptiveHeight = false; 
    bool adaptiveWidth = false;

    int margin = 0;
    int buttonHeight = 20;
    glm::ivec3 buttonColor = glm::ivec3(0);

    void informChildrenOfUpdate();

protected:
    void click(int mX, int mY) override;
};

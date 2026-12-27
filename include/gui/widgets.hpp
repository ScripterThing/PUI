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

    void update(int mX, int mY) override;
    void render(Shader& shader) override;

private:
    std::vector<std::unique_ptr<GuiElement>> elements;

protected:
    void click(int mX, int mY) override;
};

class Button : public GuiElement {
public:
    Button(glm::ivec3 color, std::string text, const std::string& texture = "BLANK") : GuiElement(color, texture) {
        bgColor = color;
        this->text = text;
    }

    void update(int mX, int mY) override;

    void render(Shader& shader) override;
protected:
    glm::ivec3 bgColor;

    std::string text;

    int margin = 2;
};

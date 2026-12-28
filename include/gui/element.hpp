#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>
#include <functional>

#include "object/quad.hpp"
#include "gui/font.hpp"

struct UiTransform {
    glm::ivec2 position;
    glm::ivec2 size;

    glm::ivec2 offset;

    glm::ivec2 screenPos() const { return position + offset; }

    int top() const { return screenPos().y; }
    int left() const { return screenPos().x; }
    int right() const { return screenPos().x + size.x; }
    int bottom() const { return screenPos().y + size.y; }

    int centerX() const { return screenPos().x + (size.x / 2); }
    int centerY() const { return screenPos().y + (size.y / 2); }
};

class GuiElement {
public:
    GuiElement(glm::ivec3 color, const std::string& texture = "BLANK");
    ~GuiElement();

    GuiElement(const GuiElement&) = delete;
    GuiElement& operator=(const GuiElement&) = delete;

    GuiElement(GuiElement&& other) noexcept = default;
    GuiElement& operator=(GuiElement&& other) noexcept = default;

    UiTransform transform;
    glm::ivec3 color;

    virtual void update(int mX, int mY);

    void processClick(int mX, int mY, int button);

    virtual void render(Shader& shader);
    
    void parentUpdated();
    void setParent(GuiElement* p) { parent = p; parentUpdated(); }

    virtual void setPosition(int x, int y);
    virtual void setSize(int w, int h);

    void setOnClick(std::function<void()> callback) { m_OnClick = callback; }
    void setOnHover(std::function<void()> callback) { m_OnHover = callback; }
    void setOnHoverLeft(std::function<void()> callback) { m_OnHoverLeft = callback; }

    void setTexture(const std::string& texture) { quad.setTexture(texture); }

    void setActive(bool bl) { active = bl; }

    glm::mat4 getModelMatrix() const;
    
    bool isActive() { return active; } 
    virtual bool isHovered() { return hovered; }

protected:
    std::function<void()> m_OnClick;
    std::function<void()> m_OnHover;
    std::function<void()> m_OnHoverLeft;

    GuiElement* parent = nullptr;

    Quad quad;
    std::string texturePath;

    bool active = true;
    bool hovered;

    virtual void hoverLeft(int mX, int mY) { if(m_OnHoverLeft) m_OnHoverLeft(); }
    virtual void hover(int mX, int mY) { if(m_OnHover) m_OnHover(); }
    virtual void click(int mX, int mY) { if(m_OnClick) m_OnClick(); }
};

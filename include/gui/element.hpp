#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <string>
#include <functional>

#include "object/quad.hpp"
#include "gui/font.hpp"

#include "ui.hpp"

enum SizeAnchor {
    NONE,
    FULL_WIDTH,
    FULL_HEIGHT
};

enum SizeContribution {
    Include,
    Exclude
};

struct UiTransform {
    glm::ivec2 position;
    glm::ivec2 size;

    glm::ivec2 offset;

    glm::ivec2 screenPos() const { return position + offset; }

    int top() const { return screenPos().y; }
    int left() const { return screenPos().x; }
    int right() const { return screenPos().x + size.x; }
    int bottom() const { return screenPos().y + size.y; }

    int relTop() const { return position.y; }
    int relLeft() const { return position.x; }
    int relRight() const { return position.x + size.x; }
    int relBottom() const { return position.y + size.y; }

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

    UiTransform transform = {glm::ivec2(0), glm::ivec2(0), glm::ivec2(0)};
    glm::ivec3 color = glm::ivec3(0);

    virtual void update(int mX, int mY);

    void processClick(int mX, int mY, int button);

    virtual void render(Shader& shader);
    
    virtual void parentUpdated();
    void setParent(GuiElement* p) { parent = p; parentUpdated(); }

    virtual void setPosition(int x, int y, bool report = true);
    virtual void setSize(int w, int h, bool report = true);

    void setHorizontalAnchor(SizeAnchor anchor) { horizontalAnchor = anchor; }
    void setVerticalAnchor(SizeAnchor anchor) { verticalAnchor = anchor; }

    void setOnClick(std::function<void(GuiElement&)> callback) { m_OnClick = callback; }
    void setOnHover(std::function<void(GuiElement&)> callback) { m_OnHover = callback; }
    void setOnHoverLeft(std::function<void(GuiElement&)> callback) { m_OnHoverLeft = callback; }
    void setOnHoverChildrenLeft(std::function<void(GuiElement&)> callback) { m_OnHoverChildrenLeft = callback; }

    void setTexture(const std::string& texture) { quad.setTexture(texture); }

    void setActive(bool bl) { active = bl; }

    void setSizeContribution(SizeContribution sz) { contribution = sz; }

    virtual void setMargin(int m) { margin = m; }
    int getMargin() { return margin; }

    virtual bool childrenHovered() { return hovered; }

    SizeContribution getSizeContribution() { return contribution; }

    glm::mat4 getModelMatrix() const;
    
    bool isActive() { return active; } 
    virtual bool isHovered() { return hovered; }
    bool areChildrenHovered() { return childrenHover; }

    virtual void childUpdated();

protected:
    std::function<void(GuiElement&)> m_OnClick;
    std::function<void(GuiElement&)> m_OnHover;
    std::function<void(GuiElement&)> m_OnHoverLeft;
    std::function<void(GuiElement&)> m_OnHoverChildrenLeft;

    SizeAnchor horizontalAnchor = SizeAnchor::NONE;
    SizeAnchor verticalAnchor = SizeAnchor::NONE;
    SizeContribution contribution = SizeContribution::Include;

    GuiElement* parent = nullptr;

    Quad quad;
    std::string texturePath;

    int margin = 0;

    bool active = true;
    bool hovered = false;
    bool childrenHover = false;

    virtual void hoverChildrenLeft(int mY, int mX);
    virtual void hoverLeft(int mX, int mY); 
    virtual void hover(int mX, int mY) { if(m_OnHover) m_OnHover(*this); }
    virtual void click(int mX, int mY) { if(m_OnClick) m_OnClick(*this); }
};

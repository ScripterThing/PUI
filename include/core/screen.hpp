#pragma once

#include <chrono>
#define GLM_ENABLE_EXPERIMENTAL

#include <iostream>
#include <vector>
#include <utility>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

#include "object/quad.hpp"
#include "core/shader.hpp"
#include "util/futils.hpp"
#include "texture/atlas.hpp"
#include "gui/element.hpp"
#include "gui/widgets.hpp"
#include "gui/font.hpp"

#include "ui.hpp"

class Screen {
public:
    static Screen& getInstance(int width = 1600, int height = 900) {
        static Screen instance(width, height);
        return instance;
    }

    void init();

    void update(float deltatime);

    template<typename T, typename... Args>
    T& addElement(Args&&... args) {
        auto element = std::make_unique<T>(std::forward<Args>(args)...);

        T& reference = *element;
        elements.push_back(std::move(element));

        return reference;
    }

    int rL;

    glm::mat4 projection;

    void windowChanged(int width, int height);
    void inputDetected(int key, int action);

    void mousePos(int mX, int mY) { mouseX = mX; mouseY = mY; }

    int width() const { return screenWidth; }
    int height() const { return screenHeight; }

    static int getWidth() { return getInstance().width(); }
    static int getHeight() { return getInstance().height(); }
private:
    Screen(int width, int height);
    ~Screen();

    int screenWidth, screenHeight;

    Font font;

    Shader shader;
    
    std::vector<std::unique_ptr<GuiElement>> elements;

    float runtime;

    int mouseX, mouseY;

    void render(float deltatime);
};

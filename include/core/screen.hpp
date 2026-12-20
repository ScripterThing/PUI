#pragma once

#define GLM_ENABLE_EXPERIMENTAL

#include <iostream>
#include <vector>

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

class Screen {
public:
    Screen(int width, int height);
    ~Screen();

    void init();

    void update(float deltatime);

    glm::mat4 projection;

    void windowChanged(int width, int height);

private:
    int screenWidth, screenHeight;

    Shader shader;
    
    std::vector<GuiElement> elements;

    float runtime;

    void render(float deltatime);
};
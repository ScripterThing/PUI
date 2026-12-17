#pragma once

#include <iostream>
#include <vector>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "object/quad.hpp"
#include "core/shader.hpp"
#include "util/futils.hpp"

class Screen {
public:
    Screen(int width, int height);
    ~Screen();

    void init();

    void update(float deltatime);

    glm::mat4 projection;

    void windowChanged(int width, int height);

private:
    Shader shader;

    std::vector<Quad> quads;

    float runtime;

    void render(float deltatime);
};
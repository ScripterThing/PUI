#include "core/screen.hpp"

Screen::Screen(int width, int height) : projection(), shader("blit") {
    projection = glm::ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f);
}

Screen::~Screen() {

}

void Screen::init() {
    shader.init();

    quads.emplace_back("image.png");
}

void Screen::update(float deltatime) {
    runtime += deltatime;

    Quad& q = quads[0];

    q.transform.position.x = 150.0f + cos(runtime ) * 100.0f;
    q.transform.position.y = 150.0f + sin(runtime ) * 100.0f;

    this->render(deltatime);
}

void Screen::render(float deltatime) {
    shader.use();

    shader.setMat4("u_projection", projection);

    for(Quad& quad : quads) {
        shader.setMat4("u_model", quad.getModelMatrix());
        quad.render(shader);
    }
}

void Screen::windowChanged(int width, int height) {
    glViewport(0, 0, width, height);

    projection = glm::ortho(
        0.0f,
        static_cast<float>(width),
        static_cast<float>(height),
        0.0f,
        -1.0f,
        1.0f
    );
}
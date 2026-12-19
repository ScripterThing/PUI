#include "core/screen.hpp"

Screen::Screen(int width, int height) : projection(), shader("blit") {
    screenWidth = width;
    screenHeight = height;
    projection = glm::ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f);
}

Screen::~Screen() {

}

void Screen::init() {
    AtlasManager::getInstance().init();

    shader.init();

    quads.reserve(100);

    Quad& q = quads.emplace_back("image.png");
    q.transform.position.x = 0.0f;
    q.transform.position.y = 0.0f;
    q.transform.scale.x = 150.0f;
    q.transform.scale.y = 150.0f;

    Quad& q2 = quads.emplace_back("d.png");
    q2.transform.position.x = 300.0f;
    q2.transform.position.y = 512.0f;
    q2.transform.scale.x = 300.0f;
    q2.transform.scale.y = 300.0f;

    Quad& q3 = quads.emplace_back("ins.png");
    q3.transform.position.x = 900.0f;
    q3.transform.position.y = 150.0f;
    q3.transform.scale.x = 300.0f;
    q3.transform.scale.y = 512.0f;

    Quad& q4 = quads.emplace_back("hellotriangle.png");
    q4.transform.position.x = 1250.0f;
    q4.transform.position.y = 150.0f;
    q4.transform.scale.x = 300.0f;
    q4.transform.scale.y = 200.0f;

    Quad& q5 = quads.emplace_back("//atlas_texture//");
    q5.transform.position.x = 544.0f;
    q5.transform.position.y = 194.0f;
    q5.transform.scale.x = 512.0f;
    q5.transform.scale.y = 512.0f;
}

void Screen::update(float deltatime) {
    runtime += deltatime;

    this->render(deltatime);
}

void Screen::render(float deltatime) {
    shader.use();

    glBindTexture(GL_TEXTURE_2D, AtlasManager::getInstance().getAtlasTexture());
    shader.setMat4("u_projection", projection);

    for(Quad& quad : quads) {
        shader.setMat4("u_model", quad.getModelMatrix());
        quad.render(shader);
    }
}

void Screen::windowChanged(int width, int height) {
    screenWidth = width;
    screenHeight = height;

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
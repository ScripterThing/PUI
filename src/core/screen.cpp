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

    elements.reserve(100);

    GuiElement& el1 = elements.emplace_back(glm::vec3(1), "//atlas_texture//");
    el1.transform.position = glm::ivec2(0.0f, 0.0f);
    el1.transform.size = glm::ivec2(screenWidth, screenHeight);

    GuiElement& el = elements.emplace_back(glm::vec3(0.0f, 0.169f, 0.212f));
    el.transform.position = glm::ivec2(0.0f, 0.0f);
    el.transform.size = glm::ivec2(screenWidth, 25);
}

void Screen::update(float deltatime) {
    runtime += deltatime;

    this->render(deltatime);
}

void Screen::render(float deltatime) {
    shader.use();

    glBindTexture(GL_TEXTURE_2D, AtlasManager::getInstance().getAtlasTexture());
    shader.setMat4("u_projection", projection);

    for(GuiElement& element : elements) {
        shader.setMat4("u_model", element.getModelMatrix());
        shader.setVec3("color", element.color);
        element.render();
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
#include "core/screen.hpp"

Screen::Screen(int width, int height) : projection(), shader("blit"), font("resources/fonts/arial.ttf") {
    screenWidth = width;
    screenHeight = height;
    projection = glm::ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f);
}

Screen::~Screen() {

}

void Screen::init() {
    TextManager::getInstance().init();
    TextManager::getInstance().setProjection(projection);

    AtlasManager::getInstance().init();

    shader.init();

    elements.reserve(100);

    std::unique_ptr<GuiElement> el1 = std::make_unique<GuiElement>(glm::ivec3(255), "//atlas_texture//");
    el1->transform.position = glm::ivec2(0, 0);
    el1->transform.size = glm::ivec2(screenWidth, screenHeight);

    std::unique_ptr<GuiElement> el = std::make_unique<GuiElement>(glm::ivec3(0, 43, 54));
    el->transform.position = glm::ivec2(0, 0);
    el->transform.size = glm::ivec2(screenWidth, 25);

    std::unique_ptr<Button> b = std::make_unique<Button>(glm::ivec3(0, 43, 54), "Press");
    b->transform.position = glm::ivec2(150, 150);
    b->transform.size = glm::ivec2(50, 20);

    std::unique_ptr<Panel> p = std::make_unique<Panel>(glm::ivec3(0, 43, 54));
    p->transform.position = glm::ivec2(600, 150);
    p->transform.size = glm::ivec2(300, 500);

    elements.push_back(std::move(el1));
    elements.push_back(std::move(el));
    elements.push_back(std::move(b));
    elements.push_back(std::move(p));
}

void Screen::update(float deltatime) {
    runtime += deltatime;

    for(std::unique_ptr<GuiElement>& element : elements) {
        element->update(mouseX, mouseY);
    }

    this->render(deltatime);
}

void Screen::render(float deltatime) {
    shader.use();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, AtlasManager::getInstance().getAtlasTexture());

    shader.setMat4("u_projection", projection);

    for(std::unique_ptr<GuiElement>& element : elements) {
        shader.setMat4("u_model", element->getModelMatrix());
        shader.setVec3("color", glm::vec3((float)element->color.r / 255.0f, (float)element->color.g / 255.0f, (float)element->color.b / 255.0f));
        element->render();
    }
}

void Screen::inputDetected(int key, int action) {
    if(action == GLFW_PRESS)
        for(std::unique_ptr<GuiElement>& element : elements) {
            element->processClick(mouseX, mouseY, key);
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

    TextManager::getInstance().setProjection(projection);
}
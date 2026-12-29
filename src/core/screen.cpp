#include "core/screen.hpp"
#include "ui.hpp"
#include <memory>

void checkGLError(const char* location) {
    GLenum err;

    while ((err = glGetError()) != GL_NO_ERROR) {
        std::cout << "OpenGL error at "
                  << location << ": " << err << std::endl;
    }
}

Screen::Screen(int width, int height) : projection(), shader("blit"), font("resources/fonts/arial.ttf") {
    screenWidth = width;
    screenHeight = height;
    projection = glm::ortho(0.0f, (float)width, (float)height, 0.0f, -1.0f, 1.0f);
}

Screen::~Screen() {

}

void Screen::init() {
    TextManager::getInstance().init();
    TextManager::getInstance().setActiveFont("jetbrains_mono");
    TextManager::getInstance().setProjection(projection);

    AtlasManager::getInstance().init();

    shader.init();

    elements.reserve(100);
}

void Screen::update(float deltatime) {
    runtime += deltatime;

    UI::Update();

    for(std::unique_ptr<GuiElement>& element : elements) {
        if(!element->isActive())
            continue;
        element->update(mouseX, mouseY);
    }

    this->render(deltatime);
}

void Screen::render(float deltatime) {
    glDisable(GL_DEPTH_TEST);

    shader.use();

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, AtlasManager::getInstance().getAtlasTexture());

    shader.setMat4("u_projection", projection);
    for (std::unique_ptr<GuiElement>& element : elements) {
        if (!element->isActive())
            continue;
        element->render(shader);
    }
    rL = 0;
}

void Screen::inputDetected(int key, int action) {
    if(action == GLFW_PRESS)
        for(std::unique_ptr<GuiElement>& element : elements) {
            if(!element->isActive())
                continue;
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

#include "core/screen.hpp"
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

    for(std::unique_ptr<GuiElement>& element : elements) {
        if(!element->isActive())
            continue;
        element->update(mouseX, mouseY);
    }

    this->render(deltatime);
}

void Screen::render(float deltatime) {
    checkGLError("Render entry");

    glDisable(GL_DEPTH_TEST);
    checkGLError("After disabling depth test");

    shader.use();
    checkGLError("After shader.use");

    glActiveTexture(GL_TEXTURE0);
    checkGLError("After glActiveTexture");

    glBindTexture(GL_TEXTURE_2D, AtlasManager::getInstance().getAtlasTexture());
    checkGLError("After atlas bind");

    shader.setMat4("u_projection", projection);
    checkGLError("After setting projection");

    for (std::unique_ptr<GuiElement>& element : elements) {
        if (!element->isActive())
            continue;

        element->render(shader);
        checkGLError("After element render");
    }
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

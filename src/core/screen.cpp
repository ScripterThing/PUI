#include "core/screen.hpp"
#include <memory>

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

    std::unique_ptr<Panel> contentPanel = std::make_unique<Panel>(glm::ivec3(0, 33, 44));
    contentPanel->transform.position = glm::ivec2(0, 23);
    contentPanel->transform.size = glm::ivec2(300, 500);
    contentPanel->setActive(false);

    std::unique_ptr<Panel> p = std::make_unique<Panel>(glm::ivec3(0, 43, 54));
    p->transform.position = glm::ivec2(0, 0);
    p->transform.size = glm::ivec2(screenWidth, 25);
    
    Panel* contentPanelPtr = contentPanel.get();

    Button& b = p->addElement<Button>(glm::ivec3(20, 63, 74), "File");
    b.transform.position = glm::ivec2(2, 2);
    b.transform.size = glm::ivec2(50, 20);
    b.setOnClick([contentPanelPtr](){
        contentPanelPtr->setActive(true);
    });
    b.setOnHoverLeft([contentPanelPtr](){
        if(!contentPanelPtr->isHovered())
         contentPanelPtr->setActive(false);
    });

    elements.push_back(std::move(contentPanel));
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
        element->render(shader);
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

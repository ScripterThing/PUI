#include "core/face.hpp"

Face::Face() {
    screen = &Screen::getInstance();
}

void Face::init() {
    Panel& contentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    contentPanel.transform.position = glm::ivec2(0, 23);
    contentPanel.transform.size = glm::ivec2(100, 300);
    contentPanel.setActive(false);

    Button& openB = contentPanel.addElement<Button>(glm::ivec3(20, 63, 74), "Open");
    openB.transform.position = glm::ivec2(2, 2);
    openB.transform.size = glm::ivec2(96, 20);
    openB.setOnClick([](){
        std::cout << "File Opened" << std::endl;
    });

    Panel& p = screen->addElement<Panel>(glm::ivec3(0, 43, 54));
    p.transform.position = glm::ivec2(0);
    p.transform.size = glm::ivec2(screen->width(), 25);

    Panel* contPtr = &contentPanel;
    contentPanel.setOnHoverLeft([contPtr](){
        contPtr->setActive(false);
    });

    Button& b = p.addElement<Button>(glm::ivec3(20, 63, 74), "File");
    b.transform.position = glm::ivec2(2, 2);
    b.transform.size = glm::ivec2(50, 20);
    b.setOnClick([contPtr](){
        contPtr->setActive(true);
    });
    b.setOnHoverLeft([contPtr](){
        if(!contPtr->isHovered())
            contPtr->setActive(false);
    });
}

void Face::update(float deltatime) {
    this->render(deltatime);
}

void Face::render(float deltatime) {

}

Face::~Face() {

}

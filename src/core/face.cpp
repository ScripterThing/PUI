#include "core/face.hpp"

Face::Face() {
    screen = &Screen::getInstance();
}

void Face::init() {
    Panel& contentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    contentPanel.setPosition(0, 23);
    contentPanel.setSize(100, 300);
    contentPanel.setActive(false);

    Button& openB = contentPanel.addElement<Button>(glm::ivec3(20, 63, 74), "Open");
    openB.setPosition(4, 6);
    openB.setSize(92, 20);
    openB.setOnClick([](){
        std::cout << "File Opened" << std::endl;
    });

    Panel& p = screen->addElement<Panel>(glm::ivec3(0, 43, 54));
    p.setPosition(0, 0);
    p.setSize(screen->width(), 25);

    Panel* contPtr = &contentPanel;
    contentPanel.setOnHoverLeft([contPtr](){
        contPtr->setActive(false);
    });

    Button& b = p.addElement<Button>(glm::ivec3(20, 63, 74), "File");
    b.setPosition(2, 2);
    b.setSize(50, 20);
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

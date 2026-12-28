#include "core/face.hpp"

void setupFilePanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 2);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    stack.addButton("New...", false, [](){
        std::cout << "New File" << std::endl;
    });
    stack.addButton("Open...", false, [](){
        std::cout << "File Opened" << std::endl;
    });
    stack.addButton("Open Recent", false, [](){
        std::cout << "Recent Opened" << std::endl;
    });
    stack.addButton("Save", false, [](){
        std::cout << "Saved" << std::endl;
    });
    stack.addButton("Save As...", false, [](){
        std::cout << "Saved As..." << std::endl;
    });
    stack.addButton("Import", false, [](){
        std::cout << "Imported" << std::endl;
    });
    stack.addButton("Export", false, [](){
        std::cout << "Exported" << std::endl;
    });
    stack.addButton("Print", false, [](){
        std::cout << "Printed" << std::endl;
    });
    stack.addButton("Exit", false, [](){
        std::exit(0);
    });
}

void setupEditPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 2);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    stack.addButton("Undo", false, [](){
        std::cout << "Undoing" << std::endl;
    });
    stack.addButton("Redo", false, [](){
        std::cout << "Redoing" << std::endl;
    });
    stack.addButton("Cut", false, [](){
        std::cout << "Cutting" << std::endl;
    });
    stack.addButton("Copy", false, [](){
        std::cout << "Copying" << std::endl;
    });
    stack.addButton("Paste", false, [](){
        std::cout << "Pasting" << std::endl;
    });
    stack.addButton("Delete", false, [](){
        std::cout << "Deleting" << std::endl;
    });
    stack.addButton("Select All", false, [](){
        std::cout << "Selecting All" << std::endl;
    });
    stack.addButton("Find", false, [](){
        std::cout << "Finding" << std::endl;
    });
    stack.addButton("Replace", false, [](){
        std::cout << "Replacing" << std::endl;
    });
    stack.addButton("Preferences", false, [](){
        std::cout << "Looking at preferences" << std::endl;
    });
}

void setupViewPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 2);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    stack.addButton("Zoom In", false, [](){
        std::cout << "Zooming In" << std::endl;
    });
    stack.addButton("Zoom Out", false, [](){
        std::cout << "Zooming Out" << std::endl;
    });
    stack.addButton("Reset Zoom", false, [](){
        std::cout << "Resetting Zoom" << std::endl;
    });
    stack.addButton("Fullscreen", false, [](){
        std::cout << "Fullscreening" << std::endl;
    });
    stack.addButton("Show Toolbar", false, [](){
        std::cout << "Showing Toolbar" << std::endl;
    });
    stack.addButton("Show Status Bar", false, [](){
        std::cout << "Showing Status Bar" << std::endl;
    });
    stack.addButton("Show Sidebar", false, [](){
        std::cout << "Showing Sidebar" << std::endl;
    });
    stack.addButton("Show Grid", false, [](){
        std::cout << "Showing Grid" << std::endl;
    });
    stack.addButton("Show Rulers", false, [](){
        std::cout << "Showing Rulers" << std::endl;
    });
    stack.addButton("Theme", false, [](){
        std::cout << "Theming" << std::endl;
    });
}

Face::Face() {
    screen = &Screen::getInstance();
}

void Face::init() {
    Panel& fileContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    fileContentPanel.setPosition(0, 23);
    fileContentPanel.setSize(150, 300);
    fileContentPanel.setActive(false);
    fileContentPanel.setMargin(2);
    fileContentPanel.setHeightAdaptive(true);

    setupFilePanel(fileContentPanel);

    Panel& editContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    editContentPanel.setPosition(0, 23);
    editContentPanel.setSize(150, 300);
    editContentPanel.setActive(false);
    editContentPanel.setMargin(2);
    editContentPanel.setHeightAdaptive(true);

    setupEditPanel(editContentPanel);

    Panel& viewContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    viewContentPanel.setPosition(0, 23);
    viewContentPanel.setSize(170, 300);
    viewContentPanel.setActive(false);
    viewContentPanel.setMargin(2);
    viewContentPanel.setHeightAdaptive(true);

    setupViewPanel(viewContentPanel);

    Panel& p = screen->addElement<Panel>(glm::ivec3(0, 43, 54));
    p.setPosition(0, 0);
    p.setSize(screen->width(), 25);

    Panel* contPtr = &fileContentPanel;
    fileContentPanel.setOnHoverLeft([contPtr](){
        contPtr->setActive(false);
    });

    Panel* editPtr = &editContentPanel;
    editContentPanel.setOnHoverLeft([editPtr](){
        editPtr->setActive(false);
    });

    Panel* viewPtr = &viewContentPanel;
    viewContentPanel.setOnHoverLeft([viewPtr](){
        viewPtr->setActive(false);
    });

    Button& b = p.addElement<Button>(glm::ivec3(20, 63, 74), "File");
    b.setPosition(2, 2);
    b.setSize(50, 20);
    b.setOnClick([contPtr](){
        contPtr->setActive(true);
        contPtr->setPosition(2, contPtr->transform.position.y);
    });
    b.setOnHoverLeft([contPtr](){
        if(!contPtr->isHovered())
            contPtr->setActive(false);
    });

    Button& eB = p.addElement<Button>(glm::ivec3(20, 63, 74), "Edit");
    eB.setPosition(56, 2);
    eB.setSize(50, 20);
    eB.setOnClick([editPtr](){
        editPtr->setActive(true);
        editPtr->setPosition(56, editPtr->transform.position.y);
    });
    eB.setOnHoverLeft([editPtr](){
        if(!editPtr->isHovered())
            editPtr->setActive(false);
    });

    Button& vB = p.addElement<Button>(glm::ivec3(20, 63, 74), "View");
    vB.setPosition(110, 2);
    vB.setSize(50, 20);
    vB.setOnClick([viewPtr](){
        viewPtr->setActive(true);
        viewPtr->setPosition(110, viewPtr->transform.position.y);
    });
    vB.setOnHoverLeft([viewPtr](){
        if(!viewPtr->isHovered())
            viewPtr->setActive(false);
    });
}

void Face::update(float deltatime) {
    this->render(deltatime);
}

void Face::render(float deltatime) {

}

Face::~Face() {

}

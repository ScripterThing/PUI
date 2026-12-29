#include "core/face.hpp"

void setupFilePanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 0);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    stack.addButton("New...", false, [](GuiElement& self){
        std::cout << "New File" << std::endl;
    });
    stack.addButton("Open...", false, [](GuiElement& self){
        std::cout << "File Opened" << std::endl;
    });
    stack.addButton("Open Recent", false, [](GuiElement& self){
        std::cout << "Recent Opened" << std::endl;
    });
    stack.addButton("Save", false, [](GuiElement& self){
        std::cout << "Saved" << std::endl;
    });
    stack.addButton("Save As...", false, [](GuiElement& self){
        std::cout << "Saved As..." << std::endl;
    });
    stack.addButton("Import", false, [](GuiElement& self){
        std::cout << "Imported" << std::endl;
    });
    stack.addButton("Export", false, [](GuiElement& self){
        std::cout << "Exported" << std::endl;
    });
    stack.addButton("Print", false, [](GuiElement& self){
        std::cout << "Printed" << std::endl;
    });
    stack.addButton("Exit", false, [](GuiElement& self){
        std::exit(0);
    });
}

void setupEditPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 0);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    stack.addButton("Undo", false, [](GuiElement& self){
        std::cout << "Undoing" << std::endl;
    });
    stack.addButton("Redo", false, [](GuiElement& self){
        std::cout << "Redoing" << std::endl;
    });
    stack.addButton("Cut", false, [](GuiElement& self){
        std::cout << "Cutting" << std::endl;
    });
    stack.addButton("Copy", false, [](GuiElement& self){
        std::cout << "Copying" << std::endl;
    });
    stack.addButton("Paste", false, [](GuiElement& self){
        std::cout << "Pasting" << std::endl;
    });
    stack.addButton("Delete", false, [](GuiElement& self){
        std::cout << "Deleting" << std::endl;
    });
    stack.addButton("Select All", false, [](GuiElement& self){
        std::cout << "Selecting All" << std::endl;
    });
    stack.addButton("Find", false, [](GuiElement& self){
        std::cout << "Finding" << std::endl;
    });
    stack.addButton("Replace", false, [](GuiElement& self){
        std::cout << "Replacing" << std::endl;
    });
    stack.addButton("Preferences", false, [](GuiElement& self){
        std::cout << "Looking at preferences" << std::endl;
    });
}

void setupViewPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 0);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    Panel& themeP = panel.addElement<Panel>(panel.color);
    themeP.setPosition(panel.transform.size.x, 0);
    themeP.setSize(160, 100);
    themeP.setMargin(4);
    themeP.setHeightAdaptive(true);
    themeP.setActive(false);
    themeP.setSizeContribution(SizeContribution::Exclude);

    themeP.setOnHoverLeft([](GuiElement& self){
        self.setActive(false);
    });

    ButtonStack* stackPtr = &stack;
    Panel* themePtr = &themeP;

    stack.addButton("Zoom In", false, [](GuiElement& self){
        std::cout << "Zooming In" << std::endl;
    });
    stack.addButton("Zoom Out", false, [](GuiElement& self){
        std::cout << "Zooming Out" << std::endl;
    });
    stack.addButton("Reset Zoom", false, [](GuiElement& self){
        std::cout << "Resetting Zoom" << std::endl;
    });
    stack.addButton("Fullscreen", false, [](GuiElement& self){
        std::cout << "Fullscreening" << std::endl;
    });
    stack.addButton("Show Toolbar", false, [](GuiElement& self){
        std::cout << "Showing Toolbar" << std::endl;
    });
    stack.addButton("Show Status Bar", false, [](GuiElement& self){
        std::cout << "Showing Status Bar" << std::endl;
    });
    stack.addButton("Show Sidebar", false, [](GuiElement& self){
        std::cout << "Showing Sidebar" << std::endl;
    });
    stack.addButton("Show Grid", false, [](GuiElement& self){
        std::cout << "Showing Grid" << std::endl;
    });
    stack.addButton("Show Rulers", false, [](GuiElement& self){
        std::cout << "Showing Rulers" << std::endl;
    });
    Button& themeB = stack.addButton("Theme", false, [themePtr, stackPtr](GuiElement& self){
        themePtr->setPosition(themePtr->transform.position.x, self.transform.position.y + stackPtr->transform.position.y);
        themePtr->setActive(true);
    });
    themeB.setOnHoverLeft([themePtr](GuiElement& self){
        if(!themePtr->isHovered())
            themePtr->setActive(false);
    });

    ButtonStack& themeStack = themeP.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    themeStack.setPosition(0, 0);
    themeStack.setSize(themeP.transform.size.x, 100);
    themeStack.setMargin(4);
    
    themeStack.addButton("Light", false, [](GuiElement& self){
        std::cout << "Light Theme" << std::endl;
    });
    themeStack.addButton("Dark", false, [](GuiElement& self){
        std::cout << "Dark Theme" << std::endl;
    });
    themeStack.addButton("System Default", false, [](GuiElement& self){
        std::cout << "System Default Theme" << std::endl;
    });
}

void setupInsertPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    stack.setPosition(0, 0);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    Panel& shapeP = panel.addElement<Panel>(panel.color);
    shapeP.setPosition(panel.transform.size.x, 0);
    shapeP.setSize(120, 100);
    shapeP.setMargin(4);
    shapeP.setHeightAdaptive(true);
    shapeP.setSizeContribution(SizeContribution::Exclude);
    shapeP.setActive(false);

    shapeP.setOnHoverLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* shapePtr = &shapeP;

    stack.addButton("Text", false, [](GuiElement& self){
        std::cout << "Texting" << std::endl;
    });
    stack.addButton("Image", false, [](GuiElement& self){
        std::cout << "Imaging" << std::endl;
    });
    Button& shapeB = stack.addButton("Shape", false, [shapePtr](GuiElement& self){
        shapePtr->setPosition(shapePtr->transform.position.x, self.transform.relTop());
        shapePtr->setActive(true);
    });
    stack.addButton("Table", false, [](GuiElement& self){
        std::cout << "Tabling" << std::endl;
    });
    stack.addButton("Button", false, [](GuiElement& self){
        std::cout << "Buttoning" << std::endl;
    });
    stack.addButton("Checkbox", false, [](GuiElement& self){
        std::cout << "Checkboxing" << std::endl;
    });
    stack.addButton("Dropdown", false, [](GuiElement& self){
        std::cout << "Dropping Down" << std::endl;
    });
    stack.addButton("Separator", false, [](GuiElement& self){
        std::cout << "Separating" << std::endl;
    });

    shapeB.setOnHoverLeft([shapePtr](GuiElement& self){
        if(!shapePtr->isHovered())
            shapePtr->setActive(false);
    });

    ButtonStack& shapeStack = shapeP.addElement<ButtonStack>(glm::ivec3(20, 63, 74));
    shapeStack.setPosition(0, 0);
    shapeStack.setSize(shapeP.transform.size.x, 100);
    shapeStack.setMargin(4);

    shapeStack.addButton("Rectangle", false, [](GuiElement& self){
        std::cout << "Rectangle" << std::endl;
    });
    shapeStack.addButton("Circle", false, [](GuiElement& self){
        std::cout << "Circle" << std::endl;
    });
    shapeStack.addButton("Triangle", false, [](GuiElement& self){
        std::cout << "Triangle" << std::endl;
    });
    shapeStack.addButton("Line", false, [](GuiElement& self){
        std::cout << "Line" << std::endl;
    });
}

Face::Face() {
    screen = &Screen::getInstance();
}

void Face::init() {
    Panel& fileContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    fileContentPanel.setPosition(0, 25);
    fileContentPanel.setSize(150, 300);
    fileContentPanel.setActive(false);
    fileContentPanel.setMargin(2);
    fileContentPanel.setHeightAdaptive(true);

    setupFilePanel(fileContentPanel);

    Panel& editContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    editContentPanel.setPosition(0, 25);
    editContentPanel.setSize(150, 300);
    editContentPanel.setActive(false);
    editContentPanel.setMargin(2);
    editContentPanel.setHeightAdaptive(true);

    setupEditPanel(editContentPanel);

    Panel& viewContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    viewContentPanel.setPosition(0, 25);
    viewContentPanel.setSize(170, 300);
    viewContentPanel.setActive(false);
    viewContentPanel.setMargin(2);
    viewContentPanel.setHeightAdaptive(true);

    setupViewPanel(viewContentPanel);

    Panel& insertContentPanel = screen->addElement<Panel>(glm::ivec3(0, 33, 44));
    insertContentPanel.setPosition(0, 25);
    insertContentPanel.setSize(150, 300);
    insertContentPanel.setMargin(2);
    insertContentPanel.setHeightAdaptive(true);
    insertContentPanel.setActive(false);

    setupInsertPanel(insertContentPanel);

    Panel& p = screen->addElement<Panel>(glm::ivec3(0, 43, 54));
    p.setPosition(0, 0);
    p.setSize(screen->width(), 25);

    Panel* contPtr = &fileContentPanel;
    fileContentPanel.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* editPtr = &editContentPanel;
    editContentPanel.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* viewPtr = &viewContentPanel;
    viewContentPanel.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* insPtr = &insertContentPanel;
    insertContentPanel.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Button& b = p.addElement<Button>(glm::ivec3(20, 63, 74), "File");
    b.setPosition(2, 2);
    b.setSize(50, 20);
    b.setOnClick([contPtr](GuiElement& self){
        contPtr->setActive(true);
        contPtr->setPosition(2, contPtr->transform.position.y);
    });
    b.setOnHoverLeft([contPtr](GuiElement& self){
        if(!contPtr->areChildrenHovered())
            contPtr->setActive(false);
    });

    Button& eB = p.addElement<Button>(glm::ivec3(20, 63, 74), "Edit");
    eB.setPosition(56, 2);
    eB.setSize(50, 20);
    eB.setOnClick([editPtr](GuiElement& self){
        editPtr->setActive(true);
        editPtr->setPosition(56, editPtr->transform.position.y);
    });
    eB.setOnHoverLeft([editPtr](GuiElement& self){
        if(!editPtr->areChildrenHovered())
            editPtr->setActive(false);
    });

    Button& vB = p.addElement<Button>(glm::ivec3(20, 63, 74), "View");
    vB.setPosition(110, 2);
    vB.setSize(50, 20);
    vB.setOnClick([viewPtr](GuiElement& self){
        viewPtr->setActive(true);
        viewPtr->setPosition(110, viewPtr->transform.position.y);
    });
    vB.setOnHoverLeft([viewPtr](GuiElement& self){
        if(!viewPtr->areChildrenHovered())
            viewPtr->setActive(false);
    });

    Button& iB = p.addElement<Button>(glm::ivec3(20, 63, 74), "Insert");
    iB.setPosition(164, 2);
    iB.setSize(70, 20);
    iB.setOnClick([insPtr](GuiElement& self){
        insPtr->setActive(true);
        insPtr->setPosition(164, insPtr->transform.position.y);
    });
    iB.setOnHoverLeft([insPtr](GuiElement& self){
        if(!insPtr->areChildrenHovered())
            insPtr->setActive(false);
    });
}

void Face::update(float deltatime) {
    this->render(deltatime);
}

void Face::render(float deltatime) {

}

Face::~Face() {

}

#include "core/face.hpp"
#include "GLFW/glfw3.h"
#include "gui/element.hpp"
#include "gui/widgets.hpp"

#include "core/window.hpp"

void setupFilePanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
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
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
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
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
    stack.setPosition(0, 0);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    Panel& themeP = panel.addElement<Panel>(panel.color);
    themeP.setPosition(0, 0);
    themeP.setSize(160, 100);
    themeP.setMargin(4);
    themeP.setSizeAdaptive(true);
    themeP.setActive(false);
    themeP.setSizeContribution(Exclude);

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
        themePtr->setPosition(stackPtr->transform.size.x, self.transform.position.y);
        themePtr->setActive(true);
    });
    themeB.setOnHoverLeft([themePtr](GuiElement& self){
        if(!themePtr->isHovered())
            themePtr->setActive(false);
    });

    ButtonStack& themeStack = themeP.addElement<ButtonStack>(20, 63, 74);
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
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
    stack.setPosition(0, 0);
    stack.setSize(panel.transform.size.x, 300);
    stack.setMargin(4);

    Panel& shapeP = panel.addElement<Panel>(panel.color);
    shapeP.setPosition(0, 0);
    shapeP.setSize(120, 100);
    shapeP.setMargin(4);
    shapeP.setSizeAdaptive(true);
    shapeP.setSizeContribution(Exclude);
    shapeP.setActive(false);

    shapeP.setOnHoverLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* shapePtr = &shapeP;
    ButtonStack* stackPtr = &stack;

    stack.addButton("Text", false, [](GuiElement& self){
        std::cout << "Texting" << std::endl;
    });
    stack.addButton("Image", false, [](GuiElement& self){
        std::cout << "Imaging" << std::endl;
    });
    Button& shapeB = stack.addButton("Shape", false, [shapePtr, stackPtr](GuiElement& self){
        shapePtr->setPosition(stackPtr->transform.size.x, self.transform.relTop());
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

    ButtonStack& shapeStack = shapeP.addElement<ButtonStack>(20, 63, 74);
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

void setupFormatPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
    stack.setPosition(0, 0);
    stack.setSize(100, 300);
    stack.setMargin(4);

    Panel& fontP = panel.addElement<Panel>(panel.color);
    fontP.setPosition(0, 0);
    fontP.setSize(100, 100);
    fontP.setMargin(4);
    fontP.setSizeAdaptive(true);
    fontP.setSizeContribution(Exclude);
    fontP.setActive(false);

    Panel& sizeP = panel.addElement<Panel>(panel.color);
    sizeP.setPosition(0, 0);
    sizeP.setSize(100, 100);
    sizeP.setMargin(4);
    sizeP.setSizeAdaptive(true);
    sizeP.setSizeContribution(Exclude);
    sizeP.setActive(false);

    Panel& textP = panel.addElement<Panel>(panel.color);
    textP.setPosition(0, 0);
    textP.setSize(100, 100);
    textP.setMargin(4);
    textP.setSizeAdaptive(true);
    textP.setSizeContribution(Exclude);
    textP.setActive(false);

    fontP.setOnHoverLeft([](GuiElement& self){
        self.setActive(false);
    });
    sizeP.setOnHoverLeft([](GuiElement& self){
        self.setActive(false);
    });
    textP.setOnHoverLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* fontPtr = &fontP;
    Panel* sizePtr = &sizeP;
    Panel* textPtr = &textP;
    ButtonStack* stackPtr = &stack;

    Button& fontB = stack.addButton("Font", false, [fontPtr, stackPtr](GuiElement& self){
        fontPtr->setActive(true);
        fontPtr->setPosition(stackPtr->transform.size.x, self.transform.position.y);
    });
    Button& sizeB = stack.addButton("Font Size", false, [sizePtr, stackPtr](GuiElement& self){
        sizePtr->setActive(true);
        sizePtr->setPosition(stackPtr->transform.size.x, self.transform.position.y);
    });
    Button& textB = stack.addButton("Text Alignment", false, [textPtr, stackPtr](GuiElement& self){
        textPtr->setActive(true);
        textPtr->setPosition(stackPtr->transform.size.x, self.transform.position.y);
    });

    fontB.setOnHoverLeft([fontPtr](GuiElement&self){
        if(!fontPtr->isHovered())
            fontPtr->setActive(false);
    });
    sizeB.setOnHoverLeft([sizePtr](GuiElement&self){
        if(!sizePtr->isHovered())
            sizePtr->setActive(false);
    });
    textB.setOnHoverLeft([textPtr](GuiElement&self){
        if(!textPtr->isHovered())
            textPtr->setActive(false);
    });

    ButtonStack& fontStack = fontP.addElement<ButtonStack>(20, 63, 74);
    fontStack.setPosition(0, 0);
    fontStack.setSize(fontP.transform.size.x, 100);
    fontStack.setMargin(4);

    ButtonStack& sizeStack = sizeP.addElement<ButtonStack>(20, 63, 74);
    sizeStack.setPosition(0, 0);
    sizeStack.setSize(sizeP.transform.size.x, 100);
    sizeStack.setMargin(4);

    ButtonStack& textStack = textP.addElement<ButtonStack>(20, 63, 74);
    textStack.setPosition(0, 0);
    textStack.setSize(textP.transform.size.x, 100);
    textStack.setMargin(4);

    fontStack.addButton("JetBrains Mono", false, [](GuiElement& self){
        TextManager::setFont("jetbrains_mono");
    });
    fontStack.addButton("Arial", false, [](GuiElement& self){
        TextManager::setFont("arial");
    });
    fontStack.addButton("Times New Roman", false, [](GuiElement& self){
        TextManager::setFont("times");
    });

    sizeStack.addButton("Bold", false, [](GuiElement& self){
        std::cout << "Bold" << std::endl;
    });
    sizeStack.addButton("Italic", false, [](GuiElement& self){
        std::cout << "Italic" << std::endl;
    });
    sizeStack.addButton("Underline", false, [](GuiElement& self){
        std::cout << "Underline" << std::endl;
    });

    textStack.addButton("Left", false, [](GuiElement& self){
        std::cout << "Left" << std::endl;
    });
    textStack.addButton("Center", false, [](GuiElement& self){
        std::cout << "Center" << std::endl;
    });
    textStack.addButton("Right", false, [](GuiElement& self){
        std::cout << "Right" << std::endl;
    });
}

void setupToolsPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
    stack.setPosition(0, 0);
    stack.setSize(100, 100);
    stack.setMargin(4);

    stack.addButton("Settings", false, [](GuiElement& self){
        std::cout << "Settings" << std::endl;
    });
    stack.addButton("Customise", false, [](GuiElement& self){
        std::cout << "Customize" << std::endl;
    });
    stack.addButton("Extensions", false, [](GuiElement& self){
        std::cout << "Extensions" << std::endl;
    });
    stack.addButton("Developer Tools", false, [](GuiElement& self){
        std::cout << "Developer Tools" << std::endl;
    });
    stack.addButton("Debug Console", false, [](GuiElement& self){
        std::cout << "Debug Console" << std::endl;
    });
    stack.addButton("Performace Monitor", false, [](GuiElement& self){
        std::cout << "Performace Monitor" << std::endl;
    });
}

void setupWindowPanel(Panel& panel) {
    ButtonStack& stack = panel.addElement<ButtonStack>(20, 63, 74);
    stack.setPosition(0, 0);
    stack.setSize(100, 100);
    stack.setMargin(4);

    stack.addButton("Minimize", false, [](GuiElement& self){
            Window::minimize();
    });
    stack.addButton("Maximize", false, [](GuiElement& self){
            Window::maximize();
    });
    stack.addButton("Restore", false, [](GuiElement& self){
        std::cout << "Restore" << std::endl;
    });
    stack.addButton("Bring All to Front", false, [](GuiElement& self){
        std::cout << "Brining All to Front" << std::endl;
    });
    stack.addButton("New Window", false, [](GuiElement& self){
        std::cout << "New Window" << std::endl;
    });
    stack.addButton("Close Window", false, [](GuiElement& self){
            Window::close();
    });
}

Face::Face() {
    screen = &Screen::getInstance();
}

void Face::init() {
    Panel& fileContentPanel = screen->addElement<Panel>(0, 33, 44);
    fileContentPanel.setPosition(0, 25);
    fileContentPanel.setSize(150, 300);
    fileContentPanel.setActive(false);
    fileContentPanel.setMargin(2);
    fileContentPanel.setHeightAdaptive(true);
    fileContentPanel.setWidthAdaptive(true);

    setupFilePanel(fileContentPanel);

    Panel& editContentPanel = screen->addElement<Panel>(0, 33, 44);
    editContentPanel.setPosition(0, 25);
    editContentPanel.setSize(150, 300);
    editContentPanel.setActive(false);
    editContentPanel.setMargin(2);
    editContentPanel.setHeightAdaptive(true);
    editContentPanel.setWidthAdaptive(true);

    setupEditPanel(editContentPanel);

    Panel& viewContentPanel = screen->addElement<Panel>(0, 33, 44);
    viewContentPanel.setPosition(0, 25);
    viewContentPanel.setSize(170, 300);
    viewContentPanel.setActive(false);
    viewContentPanel.setMargin(2);
    viewContentPanel.setHeightAdaptive(true);
    viewContentPanel.setWidthAdaptive(true);

    setupViewPanel(viewContentPanel);

    Panel& insertContentPanel = screen->addElement<Panel>(0, 33, 44);
    insertContentPanel.setPosition(0, 25);
    insertContentPanel.setSize(150, 300);
    insertContentPanel.setMargin(2);
    insertContentPanel.setHeightAdaptive(true);
    insertContentPanel.setWidthAdaptive(true);
    insertContentPanel.setActive(false);

    setupInsertPanel(insertContentPanel);

    Panel& formatContentPanel = screen->addElement<Panel>(0, 33, 44);
    formatContentPanel.setPosition(0, 25);
    formatContentPanel.setSize(150, 300);
    formatContentPanel.setMargin(2);
    formatContentPanel.setHeightAdaptive(true);
    formatContentPanel.setWidthAdaptive(true);
    formatContentPanel.setActive(false);

    setupFormatPanel(formatContentPanel);

    Panel& toolsContentPanel = screen->addElement<Panel>(0, 33, 44);
    toolsContentPanel.setPosition(0, 25);
    toolsContentPanel.setSize(150, 300);
    toolsContentPanel.setMargin(2);
    toolsContentPanel.setHeightAdaptive(true);
    toolsContentPanel.setWidthAdaptive(true);
    toolsContentPanel.setActive(false);

    setupToolsPanel(toolsContentPanel);

    Panel& windowP = screen->addElement<Panel>(0, 33, 44);
    windowP.setPosition(0, 25);
    windowP.setSize(150, 300);
    windowP.setMargin(2);
    windowP.setHeightAdaptive(true);
    windowP.setWidthAdaptive(true);
    windowP.setActive(false);

    setupWindowPanel(windowP);

    Panel& p = screen->addElement<Panel>(0, 43, 54);
    p.setPosition(0, 0);
    p.setSize(screen->width(), 25);
    p.setHorizontalAnchor(FULL_WIDTH);

    HorizontalButtonStack& bS = p.addElement<HorizontalButtonStack>(20, 63, 74);
    bS.setPosition(0, 0);
    bS.setSize(0, 25);
    bS.setMargin(2);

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

    Panel* forPtr = &formatContentPanel;
    formatContentPanel.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* toolPtr = &toolsContentPanel;
    toolsContentPanel.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Panel* windowPtr = &windowP;
    windowP.setOnHoverChildrenLeft([](GuiElement& self){
        self.setActive(false);
    });

    Button& b = bS.addButton("File", true, [contPtr](GuiElement& self){
        contPtr->setActive(true);
        contPtr->setPosition(self.transform.position.x, 25);
    });
    b.setOnHoverLeft([contPtr](GuiElement& self){
        if(!contPtr->areChildrenHovered())
            contPtr->setActive(false);
    });

    Button& eB = bS.addButton("Edit", true, [editPtr](GuiElement& self){
        editPtr->setActive(true);
        editPtr->setPosition(self.transform.position.x, 25);
    });
    eB.setOnHoverLeft([editPtr](GuiElement& self){
        if(!editPtr->areChildrenHovered())
            editPtr->setActive(false);
    });

    Button& vB = bS.addButton("View", true, [viewPtr](GuiElement& self){
        viewPtr->setActive(true);
        viewPtr->setPosition(self.transform.position.x, 25);
    });
    vB.setOnHoverLeft([viewPtr](GuiElement& self){
        if(!viewPtr->areChildrenHovered())
            viewPtr->setActive(false);
    });

    Button& iB = bS.addButton("Insert", true, [insPtr](GuiElement& self){
        insPtr->setActive(true);
        insPtr->setPosition(self.transform.position.x, 25);
    });
    iB.setOnHoverLeft([insPtr](GuiElement& self){
        if(!insPtr->areChildrenHovered())
            insPtr->setActive(false);
    });

    Button& fB = bS.addButton("Format", true, [forPtr](GuiElement& self){
        forPtr->setActive(true);
        forPtr->setPosition(self.transform.position.x, 25);
    });
    fB.setOnHoverLeft([forPtr](GuiElement& self){
        if(!forPtr->areChildrenHovered())
            forPtr->setActive(false);
    });

    Button& tB = bS.addButton("Tools", true, [toolPtr](GuiElement& self){
        toolPtr->setActive(true);
        toolPtr->setPosition(self.transform.position.x, 25);
    });
    tB.setOnHoverLeft([toolPtr](GuiElement& self){
        if(!toolPtr->areChildrenHovered())
            toolPtr->setActive(false);
    });

    Button& wB = bS.addButton("Window", true, [windowPtr](GuiElement& self){
        windowPtr->setActive(true);
        windowPtr->setPosition(self.transform.position.x, 25);
    });
}

void Face::update(float deltatime) {
    this->render(deltatime);
}

void Face::render(float deltatime) {

}

Face::~Face() {

}

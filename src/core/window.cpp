#include "core/window.hpp"
#include "core/face.hpp"
#include <memory>

using namespace std::chrono;

void FramebufferSizeCallback(GLFWwindow* window, int width, int height) {
    Window::getInstance().windowChanged(width, height);
}

void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Window::getInstance().inputDetected(key, action);
}

void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    Window::getInstance().inputDetected(button, action);
}

Window::Window(int width, int height, const char* title): screen(Screen::getInstance()), face() {
    if(!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return;
    }

    GLAD_VERSION_MAJOR(4);
    GLAD_VERSION_MINOR(6);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    handle = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if(!handle) {
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(handle);

    if(!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(handle);
        glfwTerminate();
        return;
    }

    glfwSetFramebufferSizeCallback(handle, FramebufferSizeCallback);
    glfwSetKeyCallback(handle, KeyCallback);
    glfwSetMouseButtonCallback(handle, MouseButtonCallback);

    face = std::make_unique<Face>();
}

void Window::init() {
    screen.init();
    face->init();

    lastFrame = high_resolution_clock::now();

    while(!shouldClose()) {
        this->update();
    }
}

void Window::update() {
    auto currentFrame = high_resolution_clock::now();
    float deltatime = duration<float>(currentFrame - lastFrame).count();

    lastFrame = currentFrame;

    double mX, mY;
    glfwGetCursorPos(handle, &mX, &mY);
    screen.mousePos(static_cast<int>(mX), static_cast<int>(mY));

    glClearColor(0.39f, 0.58f, 0.92f, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    screen.update(deltatime);
    face->update(deltatime);

    glfwSwapBuffers(handle);
    glfwPollEvents();
}

void Window::windowChanged(int width, int height) {
    this->width = width;
    this->height = height;
    screen.windowChanged(width, height);
}

void Window::inputDetected(int key, int action) {
    screen.inputDetected(key, action);
}

Window::~Window() {
    glfwDestroyWindow(this->handle);
    glfwTerminate();
}

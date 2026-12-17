#include "core/window.hpp"

using namespace std::chrono;

void FramebufferSizeCallback(GLFWwindow* window, int width, int height) {
    Window::getInstance().windowChanged(width, height);
}

Window::Window(int width, int height, const char* title): screen(width, height) {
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
}

void Window::init() {
    screen.init();

    lastFrame = high_resolution_clock::now();

    while(!shouldClose()) {
        this->update();
    }
}

void Window::update() {
    auto currentFrame = high_resolution_clock::now();
    float deltatime = duration<float>(currentFrame - lastFrame).count();

    lastFrame = currentFrame;

    glClearColor(0.39f, 0.58f, 0.92f, 1);
    glClear(GL_COLOR_BUFFER_BIT);

    screen.update(deltatime);

    glfwSwapBuffers(handle);
    glfwPollEvents();
}

void Window::windowChanged(int width, int height) {
    this->width = width;
    this->height = height;
    screen.windowChanged(width, height);
}

Window::~Window() {
    glfwDestroyWindow(this->handle);
    glfwTerminate();
}
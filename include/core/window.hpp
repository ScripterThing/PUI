#pragma once

#include <iostream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <chrono>

#include "core/screen.hpp"

class Face;

class Window {
public:
    static Window& getInstance() {
        static Window instance(1600, 900, "PUI");
        return instance;
    }

    void init();

    void windowChanged(int width, int height);
    void inputDetected(int key, int action);

    bool shouldClose() {
        return glfwWindowShouldClose(handle);
    }

    GLFWwindow* getHandle() const {
        return handle;
    }

    Screen& getScreen() { return screen; }

    static void minimize() { glfwIconifyWindow(getInstance().getHandle()); }
    static void maximize() { glfwMaximizeWindow(getInstance().getHandle()); }
    static void close() { glfwSetWindowShouldClose(getInstance().getHandle(), GLFW_TRUE); }

private:
    Window(int width, int height, const char* title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    int width, height;

    GLFWwindow* handle;

    Screen& screen;
    std::unique_ptr<Face> face;

    std::chrono::_V2::system_clock::time_point lastFrame;

    void update();
};

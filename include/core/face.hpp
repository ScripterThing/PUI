#pragma once

#include "core/screen.hpp"

class Window;

class Face {
public:
    Face();
    ~Face();

    void init();

    void update(float deltatime);
    void render(float deltatime);

private:
   Screen* screen; 
};

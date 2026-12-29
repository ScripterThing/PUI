#pragma once

#include <chrono>
#include <functional>

class GuiElement;

namespace UI {
    void Schedule(std::function<void()> callback, int delay);

    void Update();
}

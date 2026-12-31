#pragma once

#include <chrono>
#include <functional>

class GuiElement;
class Panel;
class Button;
class ButtonStack;
class HorizontalButtonStack;

namespace UI {
    void Schedule(std::function<void()> callback, int delay);

    void Update();

    Panel& AddDropdown(Panel& parent, ButtonStack& buttonParent, const std::string& name);
}

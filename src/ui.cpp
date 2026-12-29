#pragma once

#include <iostream>
#include "ui.hpp"

namespace UI {
    struct ScheduledTask {
        std::function<void()> callback;
        std::chrono::steady_clock::time_point executeAt;
    };

    std::vector<ScheduledTask> tasks;
    std::vector<ScheduledTask> readyTasks;

    void Schedule(std::function<void()> callback, int delay) {
        tasks.push_back({callback, std::chrono::steady_clock::now() + std::chrono::milliseconds(delay)});
    }

    void Update() {
        auto now = std::chrono::steady_clock::now();

        for(auto it = tasks.begin(); it != tasks.end();) {
            if(now >= it->executeAt) {
                readyTasks.push_back(std::move(*it));
                it = tasks.erase(it);
            }
            else {
                it++;
            }
        }

        for(auto& task : readyTasks) {
            if(task.callback )
                task.callback();
        }
        readyTasks.clear();
    }
}

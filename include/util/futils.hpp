#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <vector>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

std::string ReadFile(const std::string& path);

std::vector<fs::path> GetFiles(
    const std::string& directory,
    const std::vector<std::string>& extensions);
#include "util/futils.hpp"

std::string ReadFile(const std::string& path) {
    std::ifstream file(path);

    if(!file.is_open()) {
        std::cerr << "Failed to open file: " << path << std::endl;
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

std::vector<fs::path> GetFiles(
    const std::string& directory,
    const std::vector<std::string>& extensions)
{
    std::vector<fs::path> files;

    for (const auto& entry : fs::directory_iterator(directory))
    {
        if (!entry.is_regular_file())
            continue;

        std::string ext = entry.path().extension().string();

        // Convert extension to lowercase
        std::transform(ext.begin(), ext.end(), ext.begin(),
            [](unsigned char c) { return std::tolower(c); });

        for (const auto& extension : extensions)
        {
            if (ext == extension)
            {
                files.push_back(entry.path());
                break;
            }
        }
    }

    return files;
}
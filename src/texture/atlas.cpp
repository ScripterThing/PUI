/*
 * MaxRects Bin Packing Implementation
 *
 * Based on the MaxRects implementation by secnot
 * https://github.com/secnot/rectpack
 *
 * Original implementation written in Python.
 * This is a C++ implementation/adaptation.
 *
 * See the original repository for its license and attribution.
 */

#include "texture/atlas.hpp"

AtlasManager::AtlasManager(int width, int height) {
    this->width = width;
    this->height = height;
    maxRects.emplace_back(0, 0, width, height);
}

void AtlasManager::init() {
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    //Missing texture

    glGenTextures(1, &missingId);
    glBindTexture(GL_TEXTURE_2D, missingId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int texWidth, texHeight, nrChannels;
    unsigned char* data = stbi_load("resources/textures/missing.png", &texWidth, &texHeight, &nrChannels, STBI_rgb_alpha);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);

    //Blank texture
    glGenTextures(1, &blankId);
    glBindTexture(GL_TEXTURE_2D, blankId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int texWidth2, texHeight2, nrChannels2;
    unsigned char* data2 = stbi_load("resources/textures/blank.png", &texWidth2, &texHeight2, &nrChannels2, STBI_rgb_alpha);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth2, texHeight2, 0, GL_RGBA, GL_UNSIGNED_BYTE, data2);

    stbi_image_free(data2);

    std::vector<fs::path> images = GetFiles("resources/textures", { ".png", ".jpg", "jpeg" });

    std::sort(images.begin(), images.end(), 
            [](const fs::path& a, const fs::path& b) {
                return fs::file_size(a) < fs::file_size(b);
            }
    );

    for(fs::path path : images) {
        texture(path.string());
    }
}

void AtlasManager::uploadTexture(const AtlasTexture& region, const unsigned char* pixels, int texWidth, int texHeight) {
    glBindTexture(GL_TEXTURE_2D, textureId);
    glTexSubImage2D(GL_TEXTURE_2D, 0, region.bounds.x, region.bounds.y, texWidth, texHeight, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
}

AtlasTexture AtlasManager::texture(const std::string& path) {
    std::string filePath = !path.starts_with("resources/textures/") ? "resources/textures/" + path : path;

    if(path == "//atlas_texture//") {
        return AtlasTexture{ 0.0f, 0.0f, 1.0f, 1.0f, Rectangle{ 0, 0, width, height } };
    }
    else if(path == "MISSING" || path == "missing.png" || filePath == "resources/textures/missing.png") {
        return AtlasTexture{ 0.0f, 0.0f, 1.0f, 1.0f, Rectangle{ 0, 0, 256, 256 } };
    }
    else if(path == "BLANK" || path == "blank.png" || filePath == "resources/textures/blank.png") {
        return AtlasTexture{ 0.0f, 0.0f, 1.0f, 1.0f, Rectangle{ 0, 0, 256, 256 } };
    }

    if(!fs::exists(filePath)) {
        return textureTarget("MISSING");
    }

    return textureTarget(filePath);
}

AtlasTexture AtlasManager::textureTarget(const std::string& path, std::string targetName) {
    if(textures.contains(path))
        return textures.at(path);

    int texWidth, texHeight, nrChannels;
    unsigned char* data = stbi_load(path.c_str(), &texWidth, &texHeight, &nrChannels, STBI_rgb_alpha);

    AtlasTexture region = addRect(texWidth, texHeight);

    uploadTexture(region, data, texWidth, texHeight);

    if(targetName != "//COPY//")
        textures.insert({path, region});
    else
        textures.insert({targetName, region});

    return region;
}

int AtlasManager::rectFitness(Rectangle& maxRect, int width, int height) {
    if(width > maxRect.width || height > maxRect.height)
        return -1;

    return std::min(maxRect.width - width, maxRect.height - height);
}

std::tuple<Rectangle, Rectangle> AtlasManager::selectPosition(int width, int height) {
    if(maxRects.empty()) 
        return std::make_tuple(Rectangle{-1, -1, -1, -1}, Rectangle{-1, -1, -1, -1});

    std::vector<std::tuple<int, int, int, Rectangle>> fit;

    for(Rectangle& m : maxRects) {
        int fitness = rectFitness(m, width, height);
        if(fitness > -1) {
            fit.emplace_back(fitness, width, height, m);
        }
    }

    if(fit.empty())
        return std::make_tuple(Rectangle{-1, -1, -1, -1}, Rectangle{-1, -1, -1, -1});

    const std::tuple<int, int, int, Rectangle>& best = *std::min_element(
        fit.begin(), fit.end(),
        [](const auto& a, const auto& b) {
            return std::get<0>(a) < std::get<0>(b);
        }
    );

    auto [fitness, w, h, m] = best;

    return std::make_tuple(Rectangle{m.x, m.y, w, h}, m);
}

std::vector<Rectangle> AtlasManager::generateSplits(Rectangle& m, Rectangle& r) {
    std::vector<Rectangle> newRects;

    if(r.left() > m.left())
    newRects.emplace_back(
        m.left(), m.top(),
        r.left() - m.left(), m.height
    );

    if(r.right() < m.right())
        newRects.emplace_back(
            r.right(), m.top(),
            m.right() - r.right(), m.height
        );

    if(r.top() > m.top())
        newRects.emplace_back(
            m.left(), m.top(),
            m.width, r.top() - m.top()
        );

    if(r.bottom() < m.bottom())
        newRects.emplace_back(
            m.left(), r.bottom(),
            m.width, m.bottom() - r.bottom()
        );

    return newRects;
}

void AtlasManager::split(Rectangle& rect) {
    std::deque<Rectangle> maxRects;

    for(Rectangle& r : this->maxRects) {
        if(r.intersects(rect)) {
            std::vector<Rectangle> splits = generateSplits(r, rect);
            maxRects.insert(maxRects.end(), splits.begin(), splits.end());
        }
        else {
            maxRects.push_back(r);
        }
    }

    this->maxRects.assign(maxRects.begin(), maxRects.end());
}

void AtlasManager::removeDuplicates() {
    std::unordered_set<Rectangle, Rectangle::Hash> contained;

    for(auto i = maxRects.begin(); i != maxRects.end(); ++i) {
        for(auto j = std::next(i); j != maxRects.end(); ++j) {
            if(i->contains(*j)) 
                contained.insert(*j);
            else if(j->contains(*i))
                contained.insert(*i);
        }
    }

    std::erase_if(maxRects, [&](const Rectangle& rect) {
        return contained.contains(rect);
    });
}

int AtlasManager::fitness(int width, int height) {
    auto [rect, maxRect] = selectPosition(width, height);
    if(rect == Rectangle{-1, -1, -1, -1})
        return -1;
    
    return rectFitness(maxRect, rect.width, rect.height);
}

AtlasTexture AtlasManager::addRect(int width, int height) {
    if(currentArea + width * height > this->width * this->height)
        return AtlasTexture{-1, -1, -1, -1, Rectangle{-1, -1, -1, -1}};

    auto [rect, _] = selectPosition(width, height);
    if(rect == Rectangle{-1, -1, -1, -1}) 
        return AtlasTexture{-1, -1, -1, -1, rect};

    split(rect);

    removeDuplicates();

    AtlasTexture tex;
    tex.bounds = rect;

    tex.u0 = (float)rect.x / this->width;
    tex.v0 = (float)rect.y / this->height;

    tex.u1 = (float)(rect.x + rect.width) / this->width;
    tex.v1 = (float)(rect.y + rect.height) / this->height;

    currentArea += width * height;

    return tex;
}

AtlasManager::~AtlasManager() {

}
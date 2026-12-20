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

#pragma once

#include <glad/gl.h>
#include <glm/glm.hpp>

#include <stb_image.h>

#include <iostream>
#include <algorithm>
#include <deque>
#include <unordered_set>
#include <tuple>
#include <vector>
#include <map>

#include "util/futils.hpp"

struct Rectangle {
    int x, y;
    int width, height;

    inline int left() const { return x; }
    inline int right() const { return x+width; }
    inline int top() const { return y; }
    inline int bottom() const { return y+height; }

    bool operator==(const Rectangle&) const = default;

    bool intersects(const Rectangle& other) const {
    return !(right() <= other.left() ||
             left() >= other.right() ||
             bottom() <= other.top() ||
             top() >= other.bottom());
    }

    bool contains(Rectangle& other) {
        return (other.y >= y && other.x >= x &&
                other.y+other.height <= y+height &&
                other.x+other.width <= x+width
        );
    }

    struct Hash {
        std::size_t operator()(const Rectangle& r) const noexcept {
            std::size_t seed = 0;
            auto combine = [&seed](int value) {
                seed ^= std::hash<int>{}(value) + 0x9e3779b9
                      + (seed << 6) + (seed >> 2);
            };

            combine(r.x);
            combine(r.y);
            combine(r.width);
            combine(r.height);
            return seed;
        }
    };
};

struct AtlasTexture {
    float u0, v0;
    float u1, v1;

    Rectangle bounds;
};

class AtlasManager {
public:
    static AtlasManager& getInstance() {
        static AtlasManager instance(10000, 10000);
        return instance;
    }

    void init();

    int rectFitness(Rectangle& max_rect, int width, int height);
    
    std::tuple<Rectangle, Rectangle> selectPosition(int width, int height);

    std::vector<Rectangle> generateSplits(Rectangle& m, Rectangle& r);

    void split(Rectangle& rect);

    void removeDuplicates();

    int fitness(int width, int height);

    AtlasTexture addRect(int width, int height);

    AtlasTexture texture(const std::string& path);

    unsigned int getAtlasTexture() const { return textureId; }
    unsigned int getMissingTexture() const { return missingId; }
    unsigned int getBlankTexture() const { return blankId; }
private:
    AtlasManager(int width, int height);
    ~AtlasManager();

    AtlasManager(const AtlasManager&) = delete;
    AtlasManager& operator=(const AtlasManager&) = delete;

    int width, height;

    unsigned int textureId;
    unsigned int missingId;
    unsigned int blankId;

    int currentArea = 0;

    std::deque<Rectangle> maxRects;

    std::map<std::string, AtlasTexture> textures;

    AtlasTexture textureTarget(const std::string& path, std::string targetName = "//COPY//");

    void uploadTexture(const AtlasTexture& region, const unsigned char* pixels, int texWidth, int texHeight);
};
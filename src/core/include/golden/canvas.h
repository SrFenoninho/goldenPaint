#pragma once

#include "rect.h"
#include <cstdint>
#include <vector>

namespace golden {

struct Color {
    uint8_t r{255};
    uint8_t g{255};
    uint8_t b{255};
    uint8_t a{255};

    auto operator<=>(const Color&) const = default;
};

struct Point {
    int x{0};
    int y{0};

    auto operator<=>(const Point&) const = default;
};

class Canvas {
public:
    Canvas(int width, int height, Color background = {255, 255, 255, 255});

    int width() const;
    int height() const;
    Color pixel(int x, int y) const;
    void setPixel(int x, int y, Color color);
    void clear(Color color);
    bool resize(int newWidth, int newHeight, Color background = {255, 255, 255, 255}, int offsetX = 0, int offsetY = 0);
    bool crop(const Rect& rect);
    bool resample(int newWidth, int newHeight, bool nearestNeighbor = false);
    void rotate90(bool clockwise);
    void flip(bool horizontal);
    void restore(int width, int height, const std::vector<uint8_t>& pixels);

    const std::vector<uint8_t>& rawData() const;
    std::vector<uint8_t>& rawData();

private:
    int m_width;
    int m_height;
    std::vector<uint8_t> m_pixels;
};

} // namespace golden

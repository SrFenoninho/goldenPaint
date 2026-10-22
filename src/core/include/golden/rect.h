#pragma once

#include <algorithm>

namespace golden {

struct Rect {
    int x{0};
    int y{0};
    int width{0};
    int height{0};

    bool isEmpty() const {
        return width <= 0 || height <= 0;
    }

    bool contains(int px, int py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }

    Rect intersect(const Rect& other) const {
        if (isEmpty() || other.isEmpty()) {
            return {0, 0, 0, 0};
        }
        const int nx = std::max(x, other.x);
        const int ny = std::max(y, other.y);
        const int r1 = x + width;
        const int b1 = y + height;
        const int r2 = other.x + other.width;
        const int b2 = other.y + other.height;
        const int nr = std::min(r1, r2);
        const int nb = std::min(b1, b2);
        if (nr <= nx || nb <= ny) {
            return {0, 0, 0, 0};
        }
        return {nx, ny, nr - nx, nb - ny};
    }

    Rect unite(const Rect& other) const {
        if (isEmpty()) {
            return other;
        }
        if (other.isEmpty()) {
            return *this;
        }
        const int nx = std::min(x, other.x);
        const int ny = std::min(y, other.y);
        const int nr = std::max(x + width, other.x + other.width);
        const int nb = std::max(y + height, other.y + other.height);
        return {nx, ny, nr - nx, nb - ny};
    }

    auto operator<=>(const Rect&) const = default;
};

} // namespace golden

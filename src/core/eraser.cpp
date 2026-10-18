#include "golden/eraser.h"

#include <algorithm>
#include <cmath>

namespace golden {

Eraser::Eraser(int size, Color eraseColor)
    : m_size(std::max(1, size)), m_eraseColor(eraseColor) {
}

int Eraser::size() const {
    return m_size;
}

void Eraser::setSize(int size) {
    m_size = std::max(1, size);
}

Color Eraser::eraseColor() const {
    return m_eraseColor;
}

void Eraser::setEraseColor(Color color) {
    m_eraseColor = color;
}

void Eraser::paintPoint(Canvas& canvas, Point p) const {
    if (m_size <= 1) {
        canvas.setPixel(p.x, p.y, m_eraseColor);
        return;
    }

    const float radius = static_cast<float>(m_size) / 2.0f;
    const int rCeil = static_cast<int>(std::ceil(radius));

    for (int dy = -rCeil; dy <= rCeil; ++dy) {
        for (int dx = -rCeil; dx <= rCeil; ++dx) {
            if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                canvas.setPixel(p.x + dx, p.y + dy, m_eraseColor);
            }
        }
    }
}

void Eraser::paintLine(Canvas& canvas, Point from, Point to) const {
    const float dx = static_cast<float>(to.x - from.x);
    const float dy = static_cast<float>(to.y - from.y);
    const float dist = std::hypot(dx, dy);

    if (dist < 1.0f) {
        paintPoint(canvas, from);
        return;
    }

    const int steps = std::max(1, static_cast<int>(std::ceil(dist * 2.0f)));
    for (int i = 0; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const int x = static_cast<int>(std::round(static_cast<float>(from.x) + t * dx));
        const int y = static_cast<int>(std::round(static_cast<float>(from.y) + t * dy));
        paintPoint(canvas, {x, y});
    }
}

} // namespace golden

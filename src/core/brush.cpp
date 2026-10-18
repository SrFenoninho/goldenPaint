#include "golden/brush.h"

#include <algorithm>
#include <cmath>

namespace golden {

SimpleBrush::SimpleBrush(Color color, int size)
    : m_color(color), m_size(std::max(1, size)) {
}

Color SimpleBrush::color() const {
    return m_color;
}

void SimpleBrush::setColor(Color color) {
    m_color = color;
}

int SimpleBrush::size() const {
    return m_size;
}

void SimpleBrush::setSize(int size) {
    m_size = std::max(1, size);
}

void SimpleBrush::paintPoint(Canvas& canvas, Point p) const {
    if (m_size <= 1) {
        canvas.setPixel(p.x, p.y, m_color);
        return;
    }

    const float radius = static_cast<float>(m_size) / 2.0f;
    const int rCeil = static_cast<int>(std::ceil(radius));

    for (int dy = -rCeil; dy <= rCeil; ++dy) {
        for (int dx = -rCeil; dx <= rCeil; ++dx) {
            if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                canvas.setPixel(p.x + dx, p.y + dy, m_color);
            }
        }
    }
}

void SimpleBrush::paintLine(Canvas& canvas, Point from, Point to) const {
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

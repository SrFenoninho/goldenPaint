#include "golden/eraser.h"
#include "mypaint_engine.h"

#include <algorithm>
#include <cmath>

namespace golden {

namespace {

Rect computeStrokeBounds(int canvasWidth, int canvasHeight, Point from, Point to, int size) {
    if (canvasWidth <= 0 || canvasHeight <= 0) {
        return {0, 0, 0, 0};
    }
    const int minX = std::min(from.x, to.x);
    const int maxX = std::max(from.x, to.x);
    const int minY = std::min(from.y, to.y);
    const int maxY = std::max(from.y, to.y);
    const int r = (size <= 1) ? 0 : static_cast<int>(std::ceil(static_cast<float>(size) / 2.0f));

    const int x0 = std::max(0, minX - r);
    const int y0 = std::max(0, minY - r);
    const int x1 = std::min(canvasWidth, maxX + r + 1);
    const int y1 = std::min(canvasHeight, maxY + r + 1);

    if (x1 <= x0 || y1 <= y0) {
        return {0, 0, 0, 0};
    }
    return {x0, y0, x1 - x0, y1 - y0};
}

} // namespace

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

Rect Eraser::paintPoint(Canvas& canvas, Point p) const {
    if (m_useMyPaint) {
        return MyPaintEngine::instance().erasePoint(canvas, p, m_size);
    }
    if (m_size <= 1) {
        canvas.setPixel(p.x, p.y, m_eraseColor);
        return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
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
    return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
}

Rect Eraser::paintLine(Canvas& canvas, Point from, Point to) const {
    if (m_useMyPaint) {
        return MyPaintEngine::instance().eraseLine(canvas, from, to, m_size);
    }
    const float dx = static_cast<float>(to.x - from.x);
    const float dy = static_cast<float>(to.y - from.y);
    const float dist = std::hypot(dx, dy);

    if (dist < 1.0f) {
        return paintPoint(canvas, from);
    }

    const int steps = std::max(1, static_cast<int>(std::ceil(dist * 2.0f)));
    for (int i = 0; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const int x = static_cast<int>(std::round(static_cast<float>(from.x) + t * dx));
        const int y = static_cast<int>(std::round(static_cast<float>(from.y) + t * dy));
        paintPoint(canvas, {x, y});
    }
    return computeStrokeBounds(canvas.width(), canvas.height(), from, to, m_size);
}

Rect Eraser::beginStroke(Canvas& canvas, Point p) const {
    m_lastStrokePoint = p;
    if (m_useMyPaint) {
        return MyPaintEngine::instance().beginEraseStroke(
            canvas, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, m_size);
    }
    return paintPoint(canvas, p);
}

Rect Eraser::continueStroke(Canvas& canvas, Point p, double dtime) const {
    if (m_useMyPaint) {
        m_lastStrokePoint = p;
        return MyPaintEngine::instance().eraseStrokeTo(
            canvas, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, dtime);
    }
    const Point prev = m_lastStrokePoint;
    m_lastStrokePoint = p;
    return paintLine(canvas, prev, p);
}

Rect Eraser::endStroke(Canvas& canvas) const {
    if (m_useMyPaint) {
        return MyPaintEngine::instance().endEraseStroke(canvas);
    }
    return {0, 0, 0, 0};
}

} // namespace golden

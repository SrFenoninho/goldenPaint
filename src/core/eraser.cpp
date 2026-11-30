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
    : m_size(std::clamp(size, 1, 100)), m_eraseColor(eraseColor) {
}

int Eraser::size() const {
    return m_size;
}

void Eraser::setSize(int size) {
    m_size = std::clamp(size, 1, 100);
}

Color Eraser::eraseColor() const {
    return m_eraseColor;
}

void Eraser::setEraseColor(Color color) {
    m_eraseColor = color;
}

Rect Eraser::paintPoint(Canvas& canvas, Point p) const {
    if (m_useMyPaint) {
        return MyPaintEngine::instance().erasePoint(canvas, p, m_size, m_eraseColor, m_pixelSquareTip);
    }
    if (m_size <= 1) {
        canvas.setPixel(p.x, p.y, m_eraseColor);
        return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
    }

    const int half = m_size / 2;
    for (int dy = 0; dy < m_size; ++dy) {
        for (int dx = 0; dx < m_size; ++dx) {
            if (!m_pixelSquareTip) {
                const int cx2 = 2 * dx + 1 - m_size;
                const int cy2 = 2 * dy + 1 - m_size;
                if (cx2 * cx2 + cy2 * cy2 > m_size * m_size) {
                    continue;
                }
            }
            canvas.setPixel(p.x - half + dx, p.y - half + dy, m_eraseColor);
        }
    }
    return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
}

Rect Eraser::paintLine(Canvas& canvas, Point from, Point to) const {
    if (m_useMyPaint) {
        return MyPaintEngine::instance().eraseLine(canvas, from, to, m_size, m_eraseColor, m_pixelSquareTip);
    }
    const int dx = std::abs(to.x - from.x);
    const int dy = -std::abs(to.y - from.y);
    const int sx = from.x < to.x ? 1 : -1;
    const int sy = from.y < to.y ? 1 : -1;
    int err = dx + dy;
    int x = from.x;
    int y = from.y;
    while (true) {
        paintPoint(canvas, {x, y});
        if (x == to.x && y == to.y) {
            break;
        }
        const int e2 = 2 * err;
        if (e2 >= dy) {
            err += dy;
            x += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y += sy;
        }
    }
    return computeStrokeBounds(canvas.width(), canvas.height(), from, to, m_size);
}

Rect Eraser::beginStroke(Canvas& canvas, Point p, float pressure) const {
    m_lastStrokePoint = p;
    if (m_useMyPaint) {
        return MyPaintEngine::instance().beginEraseStroke(
            canvas, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f,
            m_size, m_eraseColor, m_pixelSquareTip, pressure);
    }
    return paintPoint(canvas, p);
}

Rect Eraser::continueStroke(Canvas& canvas, Point p, double dtime, float pressure) const {
    if (m_useMyPaint) {
        m_lastStrokePoint = p;
        return MyPaintEngine::instance().eraseStrokeTo(
            canvas, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, dtime, pressure);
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

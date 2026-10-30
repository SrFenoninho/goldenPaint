#include "golden/brush.h"
#include "mypaint_engine.h"

#include <algorithm>
#include <cmath>

namespace golden {

namespace {

struct SprayTables {
    int16_t cosTable[10000];
    int16_t sinTable[10000];
    uint16_t sqrtTable[10000];

    SprayTables() {
        for (int i = 0; i < 10000; ++i) {
            const double angle = (static_cast<double>(i) / 10000.0) * 6.2831853;
            cosTable[i] = static_cast<int16_t>(std::round(std::cos(angle) * 32768.0));
            sinTable[i] = static_cast<int16_t>(std::round(std::sin(angle) * 32768.0));
            sqrtTable[i] = static_cast<uint16_t>(std::round(std::sqrt(static_cast<double>(i) / 10000.0) * 32768.0));
        }
    }
};

const SprayTables g_sprayTables;


uint32_t xorshift32(uint32_t& state) {
    uint32_t x = state;
    if (x == 0) {
        x = 0x12345678;
    }
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    state = x;
    return x;
}

void blendPixel(Canvas& canvas, int x, int y, Color src) {
    if (x < 0 || x >= canvas.width() || y < 0 || y >= canvas.height() || src.a == 0) {
        return;
    }
    if (src.a == 255) {
        canvas.setPixel(x, y, src);
        return;
    }
    const Color dst = canvas.pixel(x, y);
    const float sa = static_cast<float>(src.a) / 255.0f;
    const float da = static_cast<float>(dst.a) / 255.0f;
    const float outA = sa + da * (1.0f - sa);
    if (outA <= 0.0001f) {
        canvas.setPixel(x, y, {0, 0, 0, 0});
        return;
    }
    const float r = (static_cast<float>(src.r) * sa + static_cast<float>(dst.r) * da * (1.0f - sa)) / outA;
    const float g = (static_cast<float>(src.g) * sa + static_cast<float>(dst.g) * da * (1.0f - sa)) / outA;
    const float b = (static_cast<float>(src.b) * sa + static_cast<float>(dst.b) * da * (1.0f - sa)) / outA;
    const uint8_t finalA = static_cast<uint8_t>(std::clamp(std::round(outA * 255.0f), 0.0f, 255.0f));
    const uint8_t finalR = static_cast<uint8_t>(std::clamp(std::round(r), 0.0f, 255.0f));
    const uint8_t finalG = static_cast<uint8_t>(std::clamp(std::round(g), 0.0f, 255.0f));
    const uint8_t finalB = static_cast<uint8_t>(std::clamp(std::round(b), 0.0f, 255.0f));
    canvas.setPixel(x, y, {finalR, finalG, finalB, finalA});
}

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

Brush::Brush(BrushType type, Color color, int size, float opacity)
    : m_type(type), m_color(color), m_size(std::clamp(size, 1, 100)), m_opacity(std::clamp(opacity, 0.0f, 1.0f)) {
}

BrushType Brush::type() const {
    return m_type;
}

void Brush::setType(BrushType type) {
    m_type = type;
}

Color Brush::color() const {
    return m_color;
}

void Brush::setColor(Color color) {
    m_color = color;
}

int Brush::size() const {
    return m_size;
}

void Brush::setSize(int size) {
    m_size = std::clamp(size, 1, 100);
}

float Brush::opacity() const {
    return m_opacity;
}

void Brush::setOpacity(float opacity) {
    m_opacity = std::clamp(opacity, 0.0f, 1.0f);
}

void Brush::resetRng(uint32_t seed) const {
    m_rngState = (seed != 0) ? seed : 0x12345678;
}

Rect Brush::stroke_to(Canvas& target, int x0, int y0, int x1, int y1) const {
    if (x0 == x1 && y0 == y1) {
        return paintPoint(target, {x0, y0});
    }
    return paintLine(target, {x0, y0}, {x1, y1});
}

Rect Brush::paintPoint(Canvas& canvas, Point p) const {
    if (m_useMyPaint && m_type != BrushType::PixelPen) {
        return MyPaintEngine::instance().strokePoint(canvas, m_type, p, m_size, m_opacity, m_color);
    }
    const uint8_t effectiveAlpha = static_cast<uint8_t>(std::clamp(std::round(static_cast<float>(m_color.a) * m_opacity), 0.0f, 255.0f));
    if (effectiveAlpha == 0) {
        return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
    }

    if (m_size <= 1) {
        if (m_type == BrushType::PixelPen) {
            canvas.setPixel(p.x, p.y, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
        } else {
            blendPixel(canvas, p.x, p.y, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
        }
        return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
    }

    const float radius = static_cast<float>(m_size) / 2.0f;
    const int rCeil = static_cast<int>(std::ceil(radius));

    switch (m_type) {
    case BrushType::SimpleBrush: {
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                    blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
                }
            }
        }
        break;
    }
    case BrushType::Marker: {
        const int bladeHalf = std::max(1, rCeil / 3);
        const uint8_t a = effectiveAlpha;
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                    if (std::abs(dx + dy) <= bladeHalf) {
                        blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, a});
                    }
                }
            }
        }
        break;
    }
    case BrushType::Calligraphy: {
        const float theta = 0.785398f;
        const float factor = std::max(0.2f, std::abs(std::sin(theta - 0.785398f)) + 0.35f);
        const float w = std::max(1.0f, radius * factor);
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                    if (std::abs(static_cast<float>(dx - dy)) <= (w * 1.414f)) {
                        blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
                    }
                }
            }
        }
        break;
    }
    case BrushType::OilBrush: {
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                    const bool isGroove = (((p.x + dx + p.y + dy) % 3) == 0);
                    const uint8_t a = isGroove ? static_cast<uint8_t>(static_cast<float>(effectiveAlpha) * 0.4f) : effectiveAlpha;
                    blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, a});
                }
            }
        }
        break;
    }
    case BrushType::Watercolor: {
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                const float distSq = static_cast<float>(dx * dx + dy * dy);
                if (distSq <= (radius * radius)) {
                    const float u = std::sqrt(distSq) / (radius > 0.0f ? radius : 1.0f);
                    const float f = (u > 0.7f) ? (0.35f + 0.55f * ((u - 0.7f) / 0.3f)) : 0.35f;
                    const uint8_t a = static_cast<uint8_t>(std::clamp(std::round(static_cast<float>(effectiveAlpha) * f), 1.0f, 255.0f));
                    blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, a});
                }
            }
        }
        break;
    }
    case BrushType::PixelPen: {
        const int half = m_size / 2;
        for (int dy = 0; dy < m_size; ++dy) {
            for (int dx = 0; dx < m_size; ++dx) {
                canvas.setPixel(p.x - half + dx, p.y - half + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
            }
        }
        break;
    }
    case BrushType::GraphitePencil: {
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                const float distSq = static_cast<float>(dx * dx + dy * dy);
                if (distSq <= (radius * radius)) {
                    const float dist = std::sqrt(distSq);
                    const uint32_t prob = static_cast<uint32_t>(std::clamp(std::round(80.0f * (1.0f - dist / (radius + 0.1f))), 10.0f, 85.0f));
                    if ((xorshift32(m_rngState) % 100) < prob) {
                        const uint8_t a = static_cast<uint8_t>(std::clamp(std::round(static_cast<float>(effectiveAlpha) * 0.8f), 1.0f, 255.0f));
                        blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, a});
                    }
                }
            }
        }
        break;
    }
    case BrushType::Crayon: {
        for (int dy = -rCeil; dy <= rCeil; ++dy) {
            for (int dx = -rCeil; dx <= rCeil; ++dx) {
                if (static_cast<float>(dx * dx + dy * dy) <= (radius * radius)) {
                    if ((((p.x + dx) ^ (p.y + dy)) & 1) == 0 && (xorshift32(m_rngState) % 100) < 65) {
                        blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
                    }
                }
            }
        }
        break;
    }
    case BrushType::SprayCan: {
        const int droplets = std::max(6, m_size * 2);
        for (int i = 0; i < droplets; ++i) {
            const uint32_t r1 = xorshift32(m_rngState);
            const uint32_t r2 = xorshift32(m_rngState);
            const int64_t distFp = static_cast<int64_t>(m_size) * g_sprayTables.sqrtTable[r2 % 10000];
            const int32_t dx = static_cast<int32_t>((distFp * g_sprayTables.cosTable[r1 % 10000] + (1LL << 30)) >> 31);
            const int32_t dy = static_cast<int32_t>((distFp * g_sprayTables.sinTable[r1 % 10000] + (1LL << 30)) >> 31);
            blendPixel(canvas, p.x + dx, p.y + dy, {m_color.r, m_color.g, m_color.b, effectiveAlpha});
        }
        break;
    }
    }

    return computeStrokeBounds(canvas.width(), canvas.height(), p, p, m_size);
}

Rect Brush::paintLine(Canvas& canvas, Point from, Point to) const {
    if (m_useMyPaint && m_type != BrushType::PixelPen) {
        return MyPaintEngine::instance().strokeLine(canvas, m_type, from, to, m_size, m_opacity, m_color);
    }
    if (m_type == BrushType::PixelPen) {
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

    const float dx = static_cast<float>(to.x - from.x);
    const float dy = static_cast<float>(to.y - from.y);
    const float dist = std::hypot(dx, dy);

    if (dist < 1.0f) {
        return paintPoint(canvas, from);
    }

    const float radius = static_cast<float>(m_size) / 2.0f;
    const float stepDist = (m_type == BrushType::SprayCan) ? std::max(2.0f, radius * 0.4f)
                         : (m_type == BrushType::Calligraphy) ? std::max(0.5f, radius * 0.2f)
                         : std::max(0.5f, radius * 0.25f);
    const int steps = std::max(1, static_cast<int>(std::ceil(dist / stepDist)));

    for (int i = 0; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        const int x = static_cast<int>(std::round(static_cast<float>(from.x) + t * dx));
        const int y = static_cast<int>(std::round(static_cast<float>(from.y) + t * dy));
        paintPoint(canvas, {x, y});
    }

    return computeStrokeBounds(canvas.width(), canvas.height(), from, to, m_size);
}

Rect Brush::beginStroke(Canvas& canvas, Point p) const {
    m_lastStrokePoint = p;
    if (m_useMyPaint && m_type != BrushType::PixelPen) {
        return MyPaintEngine::instance().beginStroke(
            canvas, m_type, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, m_size, m_opacity, m_color);
    }
    return paintPoint(canvas, p);
}

Rect Brush::continueStroke(Canvas& canvas, Point p, double dtime) const {
    if (m_useMyPaint && m_type != BrushType::PixelPen) {
        m_lastStrokePoint = p;
        return MyPaintEngine::instance().strokeTo(
            canvas, m_type, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, dtime);
    }
    const Point prev = m_lastStrokePoint;
    m_lastStrokePoint = p;
    return paintLine(canvas, prev, p);
}

Rect Brush::endStroke(Canvas& canvas) const {
    if (m_useMyPaint && m_type != BrushType::PixelPen) {
        return MyPaintEngine::instance().endStroke(canvas, m_type);
    }
    return {0, 0, 0, 0};
}

} // namespace golden

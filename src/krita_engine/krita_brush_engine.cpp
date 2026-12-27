// Golden Paint - Krita-Derived Brush & Scanline Flood-Fill Engine
// Adapted from Krita:
//   - libs/image/kis_gauss_circle_mask_generator.cpp (Lukáš Tvrdý, Geoffry Song)
//   - plugins/paintops/colorsmudge/kis_colorsmudgeop.cpp (Silvio Heinrich)
//   - plugins/paintops/spray/spray_brush.cpp (Lukáš Tvrdý)
//   - libs/image/floodfill/kis_scanline_fill.cpp (Dmitry Kazakov)
//   SPDX-License-Identifier: GPL-2.0-or-later / GPL-3.0-or-later

#include "krita_brush_engine.h"

#include <algorithm>
#include <cmath>
#include <stack>

namespace krita_engine {

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr float kSqrt2 = 1.41421356237309504880f;

inline bool maskAllows(const QImage* mask, int x, int y)
{
    if (!mask || mask->isNull()) return true;
    if (x < 0 || y < 0 || x >= mask->width() || y >= mask->height()) return false;
    return mask->constScanLine(y)[x] > 127;
}

inline void blendPixelSrcOver(uint8_t* dp, uint8_t sr, uint8_t sg, uint8_t sb, float alpha)
{
    if (alpha <= 0.002f) return;
    float sa = std::clamp(alpha, 0.0f, 1.0f);
    float da = dp[3] / 255.0f;
    float outA = sa + da * (1.0f - sa);
    if (outA <= 1e-5f) return;
    float outR = (sr * sa + dp[0] * da * (1.0f - sa)) / outA;
    float outG = (sg * sa + dp[1] * da * (1.0f - sa)) / outA;
    float outB = (sb * sa + dp[2] * da * (1.0f - sa)) / outA;
    dp[0] = uint8_t(std::clamp(int(std::lround(outR)), 0, 255));
    dp[1] = uint8_t(std::clamp(int(std::lround(outG)), 0, 255));
    dp[2] = uint8_t(std::clamp(int(std::lround(outB)), 0, 255));
    dp[3] = uint8_t(std::clamp(int(std::lround(outA * 255.0f)), 0, 255));
}

inline void erasePixel(uint8_t* dp, float alpha)
{
    if (alpha <= 0.002f) return;
    float keep = 1.0f - std::clamp(alpha, 0.0f, 1.0f);
    dp[3] = uint8_t(std::clamp(int(std::lround(dp[3] * keep)), 0, 255));
    if (dp[3] == 0) {
        dp[0] = dp[1] = dp[2] = 0;
    }
}

inline void applyMaterialHighlight(MaterialFinish finish, float distNorm, float dx, float dy,
                                   uint8_t& r, uint8_t& g, uint8_t& b)
{
    if (finish == MaterialFinish::Matte) return;
    // Simulate light from top-left for Paint 3D Gloss / Metal finishes
    float specular = 0.0f;
    if (finish == MaterialFinish::Gloss) {
        float off = std::hypot(dx + 0.35f, dy + 0.35f);
        specular = std::max(0.0f, 1.0f - off * 1.9f) * 0.45f;
    } else if (finish == MaterialFinish::DullMetal) {
        specular = std::max(0.0f, 1.0f - distNorm * 1.25f) * 0.28f;
    } else if (finish == MaterialFinish::PolishedMetal) {
        float band = std::max(0.0f, 1.0f - std::fabs(dx + dy + 0.45f) * 2.2f);
        specular = band * 0.62f;
    }
    if (specular > 0.01f) {
        r = uint8_t(std::clamp(int(r + (255 - r) * specular), 0, 255));
        g = uint8_t(std::clamp(int(g + (255 - g) * specular), 0, 255));
        b = uint8_t(std::clamp(int(b + (255 - b) * specular), 0, 255));
    }
}

} // anonymous namespace

float KritaBrushEngine::kritaGaussMask(float distNorm, float softness)
{
    if (distNorm >= 1.0f) return 0.0f;
    float fade = std::clamp(softness, 0.02f, 0.98f);
    float center = (2.5f * (6761.0f * fade - 10000.0f)) / (kSqrt2 * 6761.0f * fade);
    float distfactor = (kSqrt2 * 12500.0f) / (6761.0f * fade);
    float denom = 2.0f * std::erf(center);
    if (std::fabs(denom) < 1e-6f) return 1.0f;
    float d = distNorm * distfactor;
    return std::clamp((std::erf(d + center) - std::erf(d - center)) / denom, 0.0f, 1.0f);
}

float KritaBrushEngine::paperGrain(int x, int y, float scale)
{
    int gx = int(std::floor(x / scale));
    int gy = int(std::floor(y / scale));
    uint32_t h = uint32_t(gx) * 374761393u + uint32_t(gy) * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= (h >> 16);
    float n1 = float(h & 0xFFFFu) / 65535.0f;

    uint32_t h2 = (uint32_t(x) * 1664525u) ^ (uint32_t(y) * 1013904223u);
    h2 = (h2 ^ (h2 >> 15)) * 2246822519u;
    float n2 = float(h2 & 0xFFFFu) / 65535.0f;
    return 0.65f * n1 + 0.35f * n2;
}

float KritaBrushEngine::nextRand01()
{
    uint32_t x = m_rng;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    m_rng = x;
    return float(x & 0x00FFFFFFu) / 16777216.0f;
}

void KritaBrushEngine::beginStroke(QImage& target, const QPointF& pos, qreal pressure,
                                   const BrushSettings& settings, const QImage* selectionMask)
{
    m_active = true;
    m_lastPos = pos;
    m_lastPressure = std::clamp(pressure, 0.1, 1.0);
    m_distCarry = 0.0;
    m_hasSmudge = false;
    m_rng = 0x9E3779B9u ^ (uint32_t(int(std::floor(pos.x()))) * 73856093u ^
                           uint32_t(int(std::floor(pos.y()))) * 19349663u);

    if (settings.preset == BrushPreset::PixelPen) {
        m_visitedW = target.width();
        m_visitedH = target.height();
        m_pixelVisited.assign(size_t(m_visitedW) * size_t(m_visitedH), 0);
        // Aseprite exact integer floor pixel coordinate: pixel (x, y) occupies [x, x+1) x [y, y+1)
        m_lastPixel = QPoint(int(std::floor(pos.x())), int(std::floor(pos.y())));
        stampPixelSquare(target, m_lastPixel.x(), m_lastPixel.y(), settings, selectionMask);
        return;
    }

    stampDab(target, pos, m_lastPressure, settings, selectionMask);
}

QRect KritaBrushEngine::strokeTo(QImage& target, const QPointF& pos, qreal pressure,
                                 const BrushSettings& settings, const QImage* selectionMask)
{
    if (!m_active) {
        beginStroke(target, pos, pressure, settings, selectionMask);
        return QRect(0, 0, target.width(), target.height());
    }

    // Aseprite-grade exact integer Bresenham line for Pixel Pen (zero drift, zero double-blend!)
    if (settings.preset == BrushPreset::PixelPen) {
        int x0 = m_lastPixel.x();
        int y0 = m_lastPixel.y();
        int x1 = int(std::floor(pos.x()));
        int y1 = int(std::floor(pos.y()));
        if (x0 == x1 && y0 == y1)
            return QRect();

        QRect dirty;
        int dx = std::abs(x1 - x0);
        int dy = -std::abs(y1 - y0);
        int sx = (x0 < x1) ? 1 : -1;
        int sy = (y0 < y1) ? 1 : -1;
        int err = dx + dy;
        while (true) {
            dirty |= stampPixelSquare(target, x0, y0, settings, selectionMask);
            if (x0 == x1 && y0 == y1) break;
            int e2 = 2 * err;
            if (e2 >= dy) { err += dy; x0 += sx; }
            if (e2 <= dx) { err += dx; y0 += sy; }
        }
        m_lastPixel = QPoint(x1, y1);
        m_lastPos = pos;
        return dirty;
    }

    qreal p1 = std::clamp(pressure, 0.1, 1.0);
    qreal dx = pos.x() - m_lastPos.x();
    qreal dy = pos.y() - m_lastPos.y();
    qreal dist = std::hypot(dx, dy);
    if (dist < 0.25)
        return QRect();

    // Krita KisSpacingInformation: adaptive dab spacing for silky smooth strokes
    qreal spacing = std::max(0.75, settings.thickness * 0.14);
    if (settings.preset == BrushPreset::SprayCan) spacing = std::max(2.0, settings.thickness * 0.30);
    else if (settings.preset == BrushPreset::Watercolor) spacing = std::max(1.5, settings.thickness * 0.22);

    QRect dirty;
    qreal traveled = spacing - m_distCarry;
    while (traveled <= dist) {
        qreal t = traveled / dist;
        QPointF pt(m_lastPos.x() + dx * t, m_lastPos.y() + dy * t);
        qreal pr = m_lastPressure + (p1 - m_lastPressure) * t;
        dirty |= stampDab(target, pt, pr, settings, selectionMask);
        traveled += spacing;
    }
    m_distCarry = dist - (traveled - spacing);
    m_lastPos = pos;
    m_lastPressure = p1;
    return dirty;
}

void KritaBrushEngine::endStroke()
{
    m_active = false;
    m_hasSmudge = false;
    m_pixelVisited.clear();
}

QRect KritaBrushEngine::stampPixelSquare(QImage& target, int cx, int cy,
                                         const BrushSettings& settings, const QImage* selectionMask)
{
    if (target.isNull() || target.format() != QImage::Format_RGBA8888)
        return QRect();

    const int W = target.width();
    const int H = target.height();
    const int sz = std::max(1, settings.thickness);
    const int half = sz / 2;
    const int rawX0 = cx - half;
    const int rawY0 = cy - half;
    const int rawX1 = rawX0 + sz - 1;
    const int rawY1 = rawY0 + sz - 1;

    const int x0 = std::max(0, rawX0);
    const int y0 = std::max(0, rawY0);
    const int x1 = std::min(W - 1, rawX1);
    const int y1 = std::min(H - 1, rawY1);
    if (x0 > x1 || y0 > y1) return QRect();

    const uint8_t pr = uint8_t(settings.color.red());
    const uint8_t pg = uint8_t(settings.color.green());
    const uint8_t pb = uint8_t(settings.color.blue());
    const float baseOpacity = float(std::clamp(settings.opacity, 0.0, 1.0));
    const bool trackVisited = (m_visitedW == W && m_visitedH == H && !m_pixelVisited.empty());

    for (int y = y0; y <= y1; ++y) {
        uint8_t* row = target.scanLine(y);
        for (int x = x0; x <= x1; ++x) {
            if (!maskAllows(selectionMask, x, y)) continue;
            if (trackVisited) {
                size_t idx = size_t(y) * size_t(W) + size_t(x);
                if (m_pixelVisited[idx]) continue;
                m_pixelVisited[idx] = 1;
            }
            if (baseOpacity >= 0.999f) {
                uint8_t* dp = row + x * 4;
                dp[0] = pr; dp[1] = pg; dp[2] = pb; dp[3] = 255;
            } else {
                blendPixelSrcOver(row + x * 4, pr, pg, pb, baseOpacity);
            }
        }
    }
    return QRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

QRect KritaBrushEngine::stampDab(QImage& target, const QPointF& center, qreal pressure,
                                 const BrushSettings& settings, const QImage* selectionMask)
{
    if (target.isNull() || target.format() != QImage::Format_RGBA8888)
        return QRect();

    const int W = target.width();
    const int H = target.height();
    const float baseOpacity = float(std::clamp(settings.opacity, 0.0, 1.0));
    const float radius = std::max(0.5f, float(settings.thickness) * 0.5f *
                                  (settings.preset == BrushPreset::PixelPen ? 1.0f : float(pressure)));

    const uint8_t pr = uint8_t(settings.color.red());
    const uint8_t pg = uint8_t(settings.color.green());
    const uint8_t pb = uint8_t(settings.color.blue());

    const int cx = int(std::floor(center.x()));
    const int cy = int(std::floor(center.y()));

    // 1. Pixel Pen (exact Aseprite integer pixel rasterizer)
    if (settings.preset == BrushPreset::PixelPen) {
        return stampPixelSquare(target, cx, cy, settings, selectionMask);
    }

    // 2. Spray Can (Krita SprayBrush Box-Muller Gaussian polar spray)
    if (settings.preset == BrushPreset::SprayCan) {
        float sprayRad = std::max(1.5f, float(settings.thickness) * 1.45f);
        int particles = std::clamp(int(sprayRad * 2.2f), 6, 120);
        int irad = int(std::ceil(sprayRad)) + 2;
        QRect bounds(std::max(0, cx - irad), std::max(0, cy - irad), 0, 0);
        bounds.setRight(std::min(W - 1, cx + irad));
        bounds.setBottom(std::min(H - 1, cy + irad));

        for (int i = 0; i < particles; ++i) {
            float u1 = std::max(1e-5f, nextRand01());
            float u2 = nextRand01();
            float g = std::fabs(std::sqrt(-2.0f * std::log(u1)) * std::cos(2.0f * kPi * u2));
            float r = g * 0.42f * sprayRad;
            if (r > sprayRad) continue;
            float ang = nextRand01() * 2.0f * kPi;
            int px = cx + int(std::lround(std::cos(ang) * r));
            int py = cy + int(std::lround(std::sin(ang) * r));
            if (px < 0 || py < 0 || px >= W || py >= H || !maskAllows(selectionMask, px, py))
                continue;
            float a = baseOpacity * (0.25f + 0.55f * (1.0f - r / sprayRad));
            blendPixelSrcOver(target.scanLine(py) + px * 4, pr, pg, pb, a);
        }
        return bounds;
    }

    int irad = int(std::ceil(radius)) + 2;
    int x0 = std::max(0, cx - irad);
    int y0 = std::max(0, cy - irad);
    int x1 = std::min(W - 1, cx + irad);
    int y1 = std::min(H - 1, cy + irad);
    if (x0 > x1 || y0 > y1) return QRect();

    // 3. Oil Brush (Krita Color Smudge engine)
    if (settings.preset == BrushPreset::OilBrush) {
        float sR = 0.0f, sG = 0.0f, sB = 0.0f, sW = 0.0f;
        int srad = std::max(1, irad / 2);
        for (int y = std::max(0, cy - srad); y <= std::min(H - 1, cy + srad); ++y) {
            const uint8_t* row = target.constScanLine(y);
            for (int x = std::max(0, cx - srad); x <= std::min(W - 1, cx + srad); ++x) {
                const uint8_t* p = row + x * 4;
                float a = p[3] / 255.0f;
                if (a > 0.02f) {
                    sR += p[0] * a; sG += p[1] * a; sB += p[2] * a; sW += a;
                }
            }
        }
        constexpr float kColorRate = 0.36f;
        constexpr float kSmudgeRate = 0.64f;
        if (!m_hasSmudge) {
            if (sW > 0.1f) {
                m_smudgeR = (sR / sW) * 0.4f + pr * 0.6f;
                m_smudgeG = (sG / sW) * 0.4f + pg * 0.6f;
                m_smudgeB = (sB / sW) * 0.4f + pb * 0.6f;
            } else {
                m_smudgeR = pr; m_smudgeG = pg; m_smudgeB = pb;
            }
            m_hasSmudge = true;
        } else if (sW > 0.1f) {
            m_smudgeR = m_smudgeR * kSmudgeRate + ((sR / sW) * 0.55f + pr * 0.45f) * (1.0f - kSmudgeRate);
            m_smudgeG = m_smudgeG * kSmudgeRate + ((sG / sW) * 0.55f + pg * 0.45f) * (1.0f - kSmudgeRate);
            m_smudgeB = m_smudgeB * kSmudgeRate + ((sB / sW) * 0.55f + pb * 0.45f) * (1.0f - kSmudgeRate);
        }

        uint8_t mr = uint8_t(std::clamp(int(std::lround(m_smudgeR * (1.0f - kColorRate) + pr * kColorRate)), 0, 255));
        uint8_t mg = uint8_t(std::clamp(int(std::lround(m_smudgeG * (1.0f - kColorRate) + pg * kColorRate)), 0, 255));
        uint8_t mb = uint8_t(std::clamp(int(std::lround(m_smudgeB * (1.0f - kColorRate) + pb * kColorRate)), 0, 255));

        for (int y = y0; y <= y1; ++y) {
            uint8_t* row = target.scanLine(y);
            for (int x = x0; x <= x1; ++x) {
                if (!maskAllows(selectionMask, x, y)) continue;
                float dx = float(x + 0.5f - center.x()) / radius;
                float dy = float(y + 0.5f - center.y()) / radius;
                float d = std::hypot(dx, dy);
                if (d >= 1.0f) continue;
                float mask = kritaGaussMask(d, 0.30f);
                float bristle = 0.76f + 0.24f * std::sin((x - y) * 1.85f);
                uint8_t rr = mr, gg = mg, bb = mb;
                applyMaterialHighlight(settings.finish, d, dx, dy, rr, gg, bb);
                blendPixelSrcOver(row + x * 4, rr, gg, bb, baseOpacity * mask * bristle * 0.65f);
            }
        }
        return QRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1);
    }

    // 4. Dab-based Krita brushes (Marker, Calligraphy, Watercolor, Graphite, Eraser, Crayon)
    for (int y = y0; y <= y1; ++y) {
        uint8_t* row = target.scanLine(y);
        for (int x = x0; x <= x1; ++x) {
            if (!maskAllows(selectionMask, x, y)) continue;
            float fx = float(x + 0.5f - center.x());
            float fy = float(y + 0.5f - center.y());
            float dx = fx / radius;
            float dy = fy / radius;
            float d = std::hypot(dx, dy);

            uint8_t rr = pr, gg = pg, bb = pb;
            float alpha = 0.0f;

            switch (settings.preset) {
            case BrushPreset::Marker:
                if (d >= 1.0f) continue;
                alpha = baseOpacity * kritaGaussMask(d, 0.14f) * 0.85f;
                applyMaterialHighlight(settings.finish, d, dx, dy, rr, gg, bb);
                break;

            case BrushPreset::Calligraphy: {
                constexpr float c = 0.70710678f;
                float rx = (fx * c + fy * c) / radius;
                float ry = (-fx * c + fy * c) / std::max(0.8f, radius * 0.26f);
                float cd = std::hypot(rx, ry);
                if (cd >= 1.0f) continue;
                alpha = baseOpacity * kritaGaussMask(cd, 0.16f);
                applyMaterialHighlight(settings.finish, cd, rx, ry, rr, gg, bb);
                break;
            }

            case BrushPreset::Watercolor: {
                if (d >= 1.0f) continue;
                float soft = kritaGaussMask(d, 0.65f);
                float wetEdge = (d > 0.62f && d < 0.96f) ? 1.28f : 0.82f;
                float grain = 0.84f + 0.16f * paperGrain(x, y, 2.5f);
                alpha = baseOpacity * soft * wetEdge * grain * 0.18f;
                break;
            }

            case BrushPreset::GraphitePencil: {
                if (d >= 1.0f) continue;
                float soft = kritaGaussMask(d, 0.42f);
                float tooth = paperGrain(x, y, 1.4f);
                if (tooth < 0.26f) continue;
                alpha = baseOpacity * soft * tooth * 0.58f;
                break;
            }

            case BrushPreset::Crayon: {
                if (d >= 1.0f) continue;
                float soft = kritaGaussMask(d, 0.24f);
                float wax = paperGrain(x, y, 2.0f);
                if (wax < 0.40f * (0.6f + 0.75f * d)) continue;
                alpha = baseOpacity * soft * (0.45f + 0.55f * wax);
                break;
            }

            case BrushPreset::Eraser:
                if (d >= 1.0f) continue;
                alpha = baseOpacity * kritaGaussMask(d, 0.22f);
                erasePixel(row + x * 4, alpha);
                continue;

            default:
                continue;
            }

            if (alpha > 0.002f)
                blendPixelSrcOver(row + x * 4, rr, gg, bb, alpha);
        }
    }
    return QRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1);
}

QRect KritaBrushEngine::floodFill(QImage& target, const QPoint& seed, const QColor& fillColor,
                                  qreal opacity, int tolerance, bool contiguous,
                                  const QImage* selectionMask)
{
    if (target.isNull() || target.format() != QImage::Format_RGBA8888)
        return QRect();
    const int W = target.width();
    const int H = target.height();
    if (seed.x() < 0 || seed.y() < 0 || seed.x() >= W || seed.y() >= H)
        return QRect();
    if (!maskAllows(selectionMask, seed.x(), seed.y()))
        return QRect();

    const uint8_t* sp0 = target.constScanLine(seed.y()) + seed.x() * 4;
    const int sr0 = sp0[0], sg0 = sp0[1], sb0 = sp0[2], sa0 = sp0[3];
    const int tol = std::clamp(tolerance, 0, 100) * 255 / 100;

    auto matches = [&](const uint8_t* p) -> bool {
        return std::abs(int(p[0]) - sr0) <= tol &&
               std::abs(int(p[1]) - sg0) <= tol &&
               std::abs(int(p[2]) - sb0) <= tol &&
               std::abs(int(p[3]) - sa0) <= tol;
    };

    const uint8_t fr = uint8_t(fillColor.red());
    const uint8_t fg = uint8_t(fillColor.green());
    const uint8_t fb = uint8_t(fillColor.blue());
    const float fa = float(std::clamp(opacity, 0.0, 1.0));
    if (tol == 0 && fa >= 0.999f && sr0 == fr && sg0 == fg && sb0 == fb && sa0 == 255)
        return QRect();

    int minX = W, minY = H, maxX = -1, maxY = -1;

    if (!contiguous) {
        for (int y = 0; y < H; ++y) {
            uint8_t* row = target.scanLine(y);
            for (int x = 0; x < W; ++x) {
                if (!maskAllows(selectionMask, x, y)) continue;
                uint8_t* p = row + x * 4;
                if (matches(p)) {
                    blendPixelSrcOver(p, fr, fg, fb, fa);
                    minX = std::min(minX, x); maxX = std::max(maxX, x);
                    minY = std::min(minY, y); maxY = std::max(maxY, y);
                }
            }
        }
        return (maxX >= minX) ? QRect(minX, minY, maxX - minX + 1, maxY - minY + 1) : QRect();
    }

    // Krita KisScanlineFill span-based scanline flood fill
    std::vector<uint8_t> visited(size_t(W) * size_t(H), 0);
    std::stack<QPoint> stack;
    stack.push(seed);

    while (!stack.empty()) {
        QPoint pt = stack.top();
        stack.pop();
        int x = pt.x(), y = pt.y();
        if (y < 0 || y >= H || x < 0 || x >= W) continue;
        if (visited[size_t(y) * W + x]) continue;

        uint8_t* row = target.scanLine(y);
        if (!maskAllows(selectionMask, x, y) || !matches(row + x * 4)) continue;

        int lx = x;
        while (lx > 0 && !visited[size_t(y) * W + (lx - 1)] &&
               maskAllows(selectionMask, lx - 1, y) && matches(row + (lx - 1) * 4)) {
            --lx;
        }
        int rx = x;
        while (rx + 1 < W && !visited[size_t(y) * W + (rx + 1)] &&
               maskAllows(selectionMask, rx + 1, y) && matches(row + (rx + 1) * 4)) {
            ++rx;
        }

        minX = std::min(minX, lx); maxX = std::max(maxX, rx);
        minY = std::min(minY, y);  maxY = std::max(maxY, y);

        bool spanUp = false, spanDown = false;
        for (int cx = lx; cx <= rx; ++cx) {
            visited[size_t(y) * W + cx] = 1;
            blendPixelSrcOver(row + cx * 4, fr, fg, fb, fa);

            if (y > 0) {
                bool ok = !visited[size_t(y - 1) * W + cx] &&
                          maskAllows(selectionMask, cx, y - 1) &&
                          matches(target.constScanLine(y - 1) + cx * 4);
                if (ok && !spanUp) { stack.push(QPoint(cx, y - 1)); spanUp = true; }
                else if (!ok) spanUp = false;
            }
            if (y + 1 < H) {
                bool ok = !visited[size_t(y + 1) * W + cx] &&
                          maskAllows(selectionMask, cx, y + 1) &&
                          matches(target.constScanLine(y + 1) + cx * 4);
                if (ok && !spanDown) { stack.push(QPoint(cx, y + 1)); spanDown = true; }
                else if (!ok) spanDown = false;
            }
        }
    }

    return (maxX >= minX) ? QRect(minX, minY, maxX - minX + 1, maxY - minY + 1) : QRect();
}

} // namespace krita_engine

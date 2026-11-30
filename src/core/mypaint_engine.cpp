#include "mypaint_engine.h"
#include "brush_presets_data.h"

extern "C" {
#include "mypaint-brush.h"
#include "mypaint-surface.h"
#include "mypaint-brush-settings.h"
}

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstdint>
#include <map>
#include <unordered_map>
#include <vector>

namespace golden {

namespace {

constexpr float kPi = 3.14159265358979323846f;
constexpr int kAccumTileSize = 64;

void rgbToHsv(float r, float g, float b, float& h, float& s, float& v) {
    const float maxVal = std::max({r, g, b});
    const float minVal = std::min({r, g, b});
    const float delta = maxVal - minVal;

    v = maxVal;
    if (maxVal <= 0.0001f) {
        s = 0.0f;
        h = 0.0f;
        return;
    }
    s = delta / maxVal;
    if (delta <= 0.0001f) {
        h = 0.0f;
        return;
    }

    if (r >= maxVal) {
        h = (g - b) / delta;
    } else if (g >= maxVal) {
        h = 2.0f + (b - r) / delta;
    } else {
        h = 4.0f + (r - g) / delta;
    }
    h /= 6.0f;
    if (h < 0.0f) {
        h += 1.0f;
    }
}

float calculateRSample(float x, float y, float aspectRatio, float sn, float cs) {
    const float yyr = (y * cs - x * sn) * aspectRatio;
    const float xxr = y * sn + x * cs;
    return yyr * yyr + xxr * xxr;
}

float calculateRrAntialiased(int xp, int yp, float x, float y,
                             float aspectRatio, float sn, float cs,
                             float invR2, float rAaStart) {
    const float pixelRight = x - static_cast<float>(xp);
    const float pixelBottom = y - static_cast<float>(yp);
    const float pixelCenterX = pixelRight - 0.5f;
    const float pixelCenterY = pixelBottom - 0.5f;
    const float pixelLeft = pixelRight - 1.0f;
    const float pixelTop = pixelBottom - 1.0f;

    float nearestX = 0.0f;
    float nearestY = 0.0f;
    float rrNear = 0.0f;

    if (pixelLeft <= 0.0f && pixelRight >= 0.0f &&
        pixelTop <= 0.0f && pixelBottom >= 0.0f) {
        nearestX = 0.0f;
        nearestY = 0.0f;
        rrNear = 0.0f;
    } else {
        const float t = pixelCenterX * cs + pixelCenterY * sn;
        nearestX = std::clamp(cs * t, pixelLeft, pixelRight);
        nearestY = std::clamp(sn * t, pixelTop, pixelBottom);
        rrNear = calculateRSample(nearestX, nearestY, aspectRatio, sn, cs) * invR2;
    }

    if (rrNear > 1.0f) {
        return rrNear;
    }

    const float centerSign = (pixelCenterX - cs) * sn - cs * (pixelCenterY + sn);
    const float radArea1 = std::sqrt(1.0f / kPi);
    const float farthestX = (centerSign < 0.0f) ? (nearestX - sn * radArea1) : (nearestX + sn * radArea1);
    const float farthestY = (centerSign < 0.0f) ? (nearestY + cs * radArea1) : (nearestY - cs * radArea1);

    const float rFar = calculateRSample(farthestX, farthestY, aspectRatio, sn, cs);
    const float rrFar = rFar * invR2;
    if (rFar < rAaStart) {
        return (rrFar + rrNear) * 0.5f;
    }

    const float visibilityNear = (1.0f - rrNear) / (1.0f + std::max(0.0f, rrFar - rrNear));
    return 1.0f - visibilityNear;
}

float presetOpaqueForBrush(BrushType type) {
    switch (type) {
    case BrushType::SprayCan: return 0.52f;
    case BrushType::Crayon: return 0.65f;
    case BrushType::GraphitePencil: return 0.70f;
    case BrushType::OilBrush: return 0.85f;
    case BrushType::Watercolor: return 1.0f;
    default: return 1.0f;
    }
}

struct GoldenSurface {
    MyPaintSurface parent;
    Canvas* canvas{nullptr};
    int minX{INT_MAX};
    int minY{INT_MAX};
    int maxX{INT_MIN};
    int maxY{INT_MIN};
    bool touched{false};
    int maxDabs{0};
    int dabCount{0};
    bool squareTip{false};
    bool useAccum{false};
    Canvas* accumCanvas{nullptr};
    int accumW{0};
    int accumH{0};
    std::unordered_map<uint64_t, std::vector<float>> accumTiles;
    std::vector<uint8_t>* touchMask{nullptr};
    int touchMaskW{0};
    int touchMaskH{0};

    void beginAccum(Canvas& c) {
        accumTiles.clear();
        accumCanvas = &c;
        accumW = c.width();
        accumH = c.height();
        useAccum = true;
    }

    void clearAccum() {
        accumTiles.clear();
        accumCanvas = nullptr;
        accumW = 0;
        accumH = 0;
        useAccum = false;
    }

    float* accumPixel(Canvas& c, int px, int py) {
        if (accumCanvas != &c || accumW != c.width() || accumH != c.height()) {
            accumTiles.clear();
            accumCanvas = &c;
            accumW = c.width();
            accumH = c.height();
        }
        const int tx = px / kAccumTileSize;
        const int ty = py / kAccumTileSize;
        const uint64_t key = (static_cast<uint64_t>(static_cast<uint32_t>(ty)) << 32) |
                             static_cast<uint32_t>(tx);
        auto it = accumTiles.find(key);
        if (it == accumTiles.end()) {
            std::vector<float> tile(static_cast<size_t>(kAccumTileSize) * kAccumTileSize * 4ULL, 0.0f);
            const int xStart = tx * kAccumTileSize;
            const int yStart = ty * kAccumTileSize;
            const int xEnd = std::min(c.width(), xStart + kAccumTileSize);
            const int yEnd = std::min(c.height(), yStart + kAccumTileSize);
            for (int y = yStart; y < yEnd; ++y) {
                for (int x = xStart; x < xEnd; ++x) {
                    const Color col = c.pixel(x, y);
                    const float a = static_cast<float>(col.a) / 255.0f;
                    const size_t off = (static_cast<size_t>(y - yStart) * kAccumTileSize +
                                        static_cast<size_t>(x - xStart)) * 4ULL;
                    tile[off + 0] = (static_cast<float>(col.r) / 255.0f) * a;
                    tile[off + 1] = (static_cast<float>(col.g) / 255.0f) * a;
                    tile[off + 2] = (static_cast<float>(col.b) / 255.0f) * a;
                    tile[off + 3] = a;
                }
            }
            it = accumTiles.emplace(key, std::move(tile)).first;
        }
        const size_t localOff = (static_cast<size_t>(py - ty * kAccumTileSize) * kAccumTileSize +
                                 static_cast<size_t>(px - tx * kAccumTileSize)) * 4ULL;
        return it->second.data() + localOff;
    }
};

int golden_surface_draw_dab(
    MyPaintSurface *self,
    float x, float y,
    float radius,
    float color_r, float color_g, float color_b,
    float opaque, float hardness,
    float alpha_eraser,
    float aspect_ratio, float angle,
    float lock_alpha,
    float colorize)
{
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (!s || !s->canvas) return 0;
    if (s->maxDabs > 0 && s->dabCount >= s->maxDabs) return 0;
    Canvas& c = *(s->canvas);

    if (radius < 0.1f || hardness <= 0.0f || opaque <= 0.0f) {
        return 0;
    }

    const float r = radius;
    const float aspect = std::max(1.0f, aspect_ratio);
    const float angleRad = angle * (kPi / 180.0f);
    const float cs = std::cos(angleRad);
    const float sn = std::sin(angleRad);

    const float rFringe = r + 1.0f;
    const int x0 = std::max(0, static_cast<int>(std::floor(x - rFringe)));
    const int y0 = std::max(0, static_cast<int>(std::floor(y - rFringe)));
    const int x1 = std::min(c.width() - 1, static_cast<int>(std::floor(x + rFringe)));
    const int y1 = std::min(c.height() - 1, static_cast<int>(std::floor(y + rFringe)));

    if (x0 > x1 || y0 > y1) return 0;

    const float invR2 = 1.0f / (r * r);
    const float clampedHardness = std::clamp(hardness, 0.0001f, 1.0f);
    const float baseOpaque = std::clamp(opaque, 0.0f, 1.0f);
    const float colorA = std::clamp(alpha_eraser, 0.0f, 1.0f);
    const float lockA = std::clamp(lock_alpha, 0.0f, 1.0f);
    const float colorizeW = std::clamp(colorize, 0.0f, 1.0f);
    const float normalW = (1.0f - lockA) * (1.0f - colorizeW);

    const float srcR = std::clamp(color_r, 0.0f, 1.0f);
    const float srcG = std::clamp(color_g, 0.0f, 1.0f);
    const float srcB = std::clamp(color_b, 0.0f, 1.0f);

    const bool useSubpixelAa = !s->squareTip && (r < 3.0f || (r / aspect) < 1.0f);
    float rAaStart = (r > 1.0f) ? (r - 1.0f) : 0.0f;
    rAaStart = (rAaStart * rAaStart) / aspect;

    const bool hasTouchMask = (s->touchMask != nullptr &&
                               s->touchMaskW == c.width() &&
                               s->touchMaskH == c.height() &&
                               s->touchMask->size() == static_cast<size_t>(c.width()) * static_cast<size_t>(c.height()));

    bool modified = false;

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            float rr = 0.0f;
            if (s->squareTip) {
                const float yy = (static_cast<float>(py) + 0.5f) - y;
                const float xx = (static_cast<float>(px) + 0.5f) - x;
                const float d = std::max(std::abs(xx), std::abs(yy));
                rr = (d * d) * invR2;
            } else if (useSubpixelAa) {
                rr = calculateRrAntialiased(px, py, x, y, aspect, sn, cs, invR2, rAaStart);
            } else {
                const float yy = (static_cast<float>(py) + 0.5f) - y;
                const float xx = (static_cast<float>(px) + 0.5f) - x;
                const float yyr = (yy * cs - xx * sn) * aspect;
                const float xxr = yy * sn + xx * cs;
                rr = (yyr * yyr + xxr * xxr) * invR2;
            }
            if (rr > 1.0f) continue;

            float maskOpa = 1.0f;
            if (clampedHardness < 0.9999f) {
                if (rr <= clampedHardness) {
                    maskOpa = 1.0f - rr * (1.0f / clampedHardness - 1.0f);
                } else {
                    maskOpa = (clampedHardness / (1.0f - clampedHardness)) * (1.0f - rr);
                }
            }
            maskOpa = std::clamp(maskOpa, 0.0f, 1.0f);
            if (maskOpa * baseOpaque <= 1e-5f) continue;

            float pr = 0.0f;
            float pg = 0.0f;
            float pb = 0.0f;
            float pa = 0.0f;
            float* acc = nullptr;
            if (s->useAccum) {
                acc = s->accumPixel(c, px, py);
                pr = acc[0];
                pg = acc[1];
                pb = acc[2];
                pa = acc[3];
            } else {
                const Color dst = c.pixel(px, py);
                pa = static_cast<float>(dst.a) / 255.0f;
                pr = (static_cast<float>(dst.r) / 255.0f) * pa;
                pg = (static_cast<float>(dst.g) / 255.0f) * pa;
                pb = (static_cast<float>(dst.b) / 255.0f) * pa;
            }

            const bool activePaint = (normalW > 0.0f && colorA > 0.0f);
            const bool activeExisting = (pa > 0.0f) &&
                                        ((normalW > 0.0f && colorA == 0.0f) || lockA > 0.0f || colorizeW > 0.0f);
            if (!activePaint && !activeExisting) {
                continue;
            }

            if (normalW > 0.0f) {
                const float opaA = maskOpa * baseOpaque * normalW;
                const float opaB = 1.0f - opaA;
                const float opaACol = opaA * colorA;
                pa = opaACol + opaB * pa;
                pr = opaACol * srcR + opaB * pr;
                pg = opaACol * srcG + opaB * pg;
                pb = opaACol * srcB + opaB * pb;
            }

            if (lockA > 0.0f && colorA > 0.0f) {
                const float opaA = maskOpa * baseOpaque * lockA * (1.0f - colorizeW);
                const float opaB = 1.0f - opaA;
                const float opaAPremul = opaA * pa;
                pr = opaAPremul * srcR + opaB * pr;
                pg = opaAPremul * srcG + opaB * pg;
                pb = opaAPremul * srcB + opaB * pb;
            }

            if (colorizeW > 0.0f && pa > 0.0001f) {
                const float rStraight = pr / pa;
                const float gStraight = pg / pa;
                const float bStraight = pb / pa;

                const float botLum = 0.2126f * rStraight + 0.7152f * gStraight + 0.0722f * bStraight;
                const float topLum = 0.2126f * srcR + 0.7152f * srcG + 0.0722f * srcB;
                const float diff = botLum - topLum;

                float cr = srcR + diff;
                float cg = srcG + diff;
                float cb = srcB + diff;

                const float lum = 0.2126f * cr + 0.7152f * cg + 0.0722f * cb;
                const float cmin = std::min({cr, cg, cb});
                const float cmax = std::max({cr, cg, cb});
                if (cmin < 0.0f && lum > cmin) {
                    const float scale = lum / (lum - cmin);
                    cr = lum + (cr - lum) * scale;
                    cg = lum + (cg - lum) * scale;
                    cb = lum + (cb - lum) * scale;
                }
                if (cmax > 1.0f && cmax > lum) {
                    const float scale = (1.0f - lum) / (cmax - lum);
                    cr = lum + (cr - lum) * scale;
                    cg = lum + (cg - lum) * scale;
                    cb = lum + (cb - lum) * scale;
                }

                cr *= pa;
                cg *= pa;
                cb *= pa;

                const float opaA = maskOpa * baseOpaque * colorizeW;
                const float opaB = 1.0f - opaA;
                pr = opaA * cr + opaB * pr;
                pg = opaA * cg + opaB * pg;
                pb = opaA * cb + opaB * pb;
            }

            if (acc) {
                acc[0] = pr;
                acc[1] = pg;
                acc[2] = pb;
                acc[3] = pa;
            }

            const uint8_t outA = static_cast<uint8_t>(std::clamp(std::round(pa * 255.0f), 0.0f, 255.0f));
            if (outA == 0) {
                c.setPixel(px, py, {0, 0, 0, 0});
            } else {
                const float invPa = 1.0f / std::max(pa, 0.0001f);
                c.setPixel(px, py, {
                    static_cast<uint8_t>(std::clamp(std::round(pr * invPa * 255.0f), 0.0f, 255.0f)),
                    static_cast<uint8_t>(std::clamp(std::round(pg * invPa * 255.0f), 0.0f, 255.0f)),
                    static_cast<uint8_t>(std::clamp(std::round(pb * invPa * 255.0f), 0.0f, 255.0f)),
                    outA
                });
            }

            if (activePaint && hasTouchMask) {
                (*s->touchMask)[static_cast<size_t>(py) * static_cast<size_t>(s->touchMaskW) + static_cast<size_t>(px)] = 1;
            }

            s->minX = std::min(s->minX, px);
            s->minY = std::min(s->minY, py);
            s->maxX = std::max(s->maxX, px);
            s->maxY = std::max(s->maxY, py);
            s->touched = true;
            modified = true;
        }
    }
    if (modified) {
        s->dabCount++;
    }
    return modified ? 1 : 0;
}

void golden_surface_get_color(
    MyPaintSurface *self,
    float x, float y,
    float radius,
    float *color_r, float *color_g, float *color_b, float *color_a)
{
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (!s || !s->canvas || s->canvas->width() <= 0 || s->canvas->height() <= 0) {
        *color_r = *color_g = *color_b = *color_a = 0.0f;
        return;
    }

    const Canvas& c = *(s->canvas);
    const int w = c.width();
    const int h = c.height();

    if (radius < 1.0f) {
        const int px = static_cast<int>(std::floor(x));
        const int py = static_cast<int>(std::floor(y));
        if (px < 0 || px >= w || py < 0 || py >= h) {
            *color_r = *color_g = *color_b = *color_a = 0.0f;
            return;
        }
        const Color col = c.pixel(px, py);
        *color_r = static_cast<float>(col.r) / 255.0f;
        *color_g = static_cast<float>(col.g) / 255.0f;
        *color_b = static_cast<float>(col.b) / 255.0f;
        *color_a = static_cast<float>(col.a) / 255.0f;
        return;
    }

    const float r = std::min(radius, 64.0f);
    const int x0 = std::max(0, static_cast<int>(std::floor(x - r)));
    const int y0 = std::max(0, static_cast<int>(std::floor(y - r)));
    const int x1 = std::min(w - 1, static_cast<int>(std::floor(x + r)));
    const int y1 = std::min(h - 1, static_cast<int>(std::floor(y + r)));

    if (x0 > x1 || y0 > y1) {
        *color_r = *color_g = *color_b = *color_a = 0.0f;
        return;
    }

    const float invR2 = 1.0f / (r * r);
    double sumWeight = 0.0;
    double sumA = 0.0;
    double sumR = 0.0;
    double sumG = 0.0;
    double sumB = 0.0;

    for (int py = y0; py <= y1; ++py) {
        const float dy = (static_cast<float>(py) + 0.5f) - y;
        for (int px = x0; px <= x1; ++px) {
            const float dx = (static_cast<float>(px) + 0.5f) - x;
            const float rr = (dx * dx + dy * dy) * invR2;
            if (rr > 1.0f) {
                continue;
            }
            const double weight = 1.0 - static_cast<double>(rr);
            const Color col = c.pixel(px, py);
            const double a = static_cast<double>(col.a) / 255.0;
            sumWeight += weight;
            sumA += weight * a;
            sumR += weight * (static_cast<double>(col.r) / 255.0) * a;
            sumG += weight * (static_cast<double>(col.g) / 255.0) * a;
            sumB += weight * (static_cast<double>(col.b) / 255.0) * a;
        }
    }

    if (sumWeight <= 0.0) {
        *color_r = *color_g = *color_b = *color_a = 0.0f;
        return;
    }

    *color_a = static_cast<float>(std::clamp(sumA / sumWeight, 0.0, 1.0));
    if (sumA > 1e-6) {
        *color_r = static_cast<float>(std::clamp(sumR / sumA, 0.0, 1.0));
        *color_g = static_cast<float>(std::clamp(sumG / sumA, 0.0, 1.0));
        *color_b = static_cast<float>(std::clamp(sumB / sumA, 0.0, 1.0));
    } else {
        *color_r = *color_g = *color_b = 0.0f;
    }
}

void golden_surface_begin_atomic(MyPaintSurface *self) {
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (s) {
        s->minX = INT_MAX;
        s->minY = INT_MAX;
        s->maxX = INT_MIN;
        s->maxY = INT_MIN;
        s->touched = false;
        s->dabCount = 0;
    }
}

void golden_surface_end_atomic(MyPaintSurface *self, MyPaintRectangle *roi) {
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (s && roi && s->touched) {
        roi->x = s->minX;
        roi->y = s->minY;
        roi->width = std::max(0, s->maxX - s->minX + 1);
        roi->height = std::max(0, s->maxY - s->minY + 1);
    } else if (roi) {
        roi->x = roi->y = roi->width = roi->height = 0;
    }
}

Rect unionDirtyRect(const Rect& a, const Rect& b) {
    if (a.isEmpty()) return b;
    if (b.isEmpty()) return a;
    const int x0 = std::min(a.x, b.x);
    const int y0 = std::min(a.y, b.y);
    const int x1 = std::max(a.x + a.width, b.x + b.width);
    const int y1 = std::max(a.y + a.height, b.y + b.height);
    return {x0, y0, x1 - x0, y1 - y0};
}

void tiltForBrush(BrushType type, float& xtilt, float& ytilt) {
    if (type == BrushType::Marker) {
        xtilt = 0.35f;
        ytilt = 0.35f;
    } else {
        xtilt = 0.0f;
        ytilt = 0.0f;
    }
}

float pressureForBrush(BrushType type) {
    return type == BrushType::Watercolor ? 0.6f : 1.0f;
}

void configureSimpleRoundBrush(MyPaintBrush* b) {
    mypaint_brush_from_defaults(b);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, 1.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, 0.0f);
    mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 2);
    mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, 0.05f);
    mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 1.0f, 1.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE_LINEARIZE, 0.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_HARDNESS, 0.9f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_DABS_PER_ACTUAL_RADIUS, 2.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_DABS_PER_BASIC_RADIUS, 0.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_DABS_PER_SECOND, 0.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ELLIPTICAL_DAB_RATIO, 1.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ELLIPTICAL_DAB_ANGLE, 0.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_SLOW_TRACKING, 0.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OFFSET_BY_RANDOM, 0.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ANTI_ALIASING, 0.5f);
}

void emitPointDab(MyPaintBrush* b, GoldenSurface& surface, float x, float y, float radius, float pressure, float xtilt, float ytilt) {
    const float eps = std::clamp(radius * 0.1f, 0.04f, 0.25f);
    surface.maxDabs = 1;
    surface.dabCount = 0;
    mypaint_brush_set_state(b, MYPAINT_BRUSH_STATE_PARTIAL_DABS, 0.99f);
    mypaint_brush_stroke_to(b, &surface.parent, x + eps, y, pressure, xtilt, ytilt, 0.02);
    surface.maxDabs = 0;
    mypaint_brush_set_state(b, MYPAINT_BRUSH_STATE_X, x);
    mypaint_brush_set_state(b, MYPAINT_BRUSH_STATE_Y, y);
    mypaint_brush_set_state(b, MYPAINT_BRUSH_STATE_ACTUAL_X, x);
    mypaint_brush_set_state(b, MYPAINT_BRUSH_STATE_ACTUAL_Y, y);
    mypaint_brush_set_state(b, MYPAINT_BRUSH_STATE_PARTIAL_DABS, 0.0f);
}

} // namespace

struct MyPaintEngine::Impl {
    std::map<BrushType, MyPaintBrush*> brushes;
    MyPaintBrush* eraserBrush{nullptr};
    GoldenSurface surface;
    float lastTargetX{0.0f};
    float lastTargetY{0.0f};
    float activeRadius{2.0f};
    float lastPressure{1.0f};
    bool activeOpacityZero{false};
    float eraseTargetX{0.0f};
    float eraseTargetY{0.0f};
    float eraseRadius{2.0f};
    float eraseLastPressure{1.0f};
    bool eraseSquareTip{false};

    Impl() {
        mypaint_surface_init(&surface.parent);
        surface.parent.draw_dab = golden_surface_draw_dab;
        surface.parent.get_color = golden_surface_get_color;
        surface.parent.begin_atomic = golden_surface_begin_atomic;
        surface.parent.end_atomic = golden_surface_end_atomic;
    }

    ~Impl() {
        for (auto& pair : brushes) {
            if (pair.second) {
                mypaint_brush_unref(pair.second);
            }
        }
        if (eraserBrush) {
            mypaint_brush_unref(eraserBrush);
        }
    }
};

MyPaintEngine& MyPaintEngine::instance() {
    static MyPaintEngine engine;
    return engine;
}

MyPaintEngine::MyPaintEngine()
    : m_impl(std::make_unique<Impl>()) {
    loadPreset(BrushType::Marker, presets::marker_json);
    loadPreset(BrushType::Calligraphy, presets::calligraphy_json);
    loadPreset(BrushType::OilBrush, presets::oil_brush_json);
    loadPreset(BrushType::Watercolor, presets::watercolor_json);
    loadPreset(BrushType::PixelPen, presets::pixel_pen_json);
    loadPreset(BrushType::GraphitePencil, presets::pencil_json);
    loadPreset(BrushType::Crayon, presets::crayon_json);
    loadPreset(BrushType::SprayCan, presets::spray_can_json);
    MyPaintBrush* simpleBrush = mypaint_brush_new();
    configureSimpleRoundBrush(simpleBrush);
    m_impl->brushes[BrushType::SimpleBrush] = simpleBrush;
    loadEraserPreset(presets::eraser_json);
}

MyPaintEngine::~MyPaintEngine() = default;

bool MyPaintEngine::loadPreset(BrushType type, const std::string& mybJson) {
    auto it = m_impl->brushes.find(type);
    MyPaintBrush* b = nullptr;
    if (it != m_impl->brushes.end()) {
        b = it->second;
    } else {
        b = mypaint_brush_new();
        m_impl->brushes[type] = b;
    }
    mypaint_brush_from_defaults(b);
    mypaint_brush_reset(b);
    const bool ok = mypaint_brush_from_string(b, mybJson.c_str());
    if (ok) {
        for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, static_cast<MyPaintBrushInput>(inp), 0);
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_OPAQUE, static_cast<MyPaintBrushInput>(inp), 0);
        }
        const float aa = mypaint_brush_get_base_value(b, MYPAINT_BRUSH_SETTING_ANTI_ALIASING);
        if (aa > 0.5f) {
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ANTI_ALIASING, 0.5f);
        }
        if (type == BrushType::Marker) {
            for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
                mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_ELLIPTICAL_DAB_RATIO, static_cast<MyPaintBrushInput>(inp), 0);
            }
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ELLIPTICAL_DAB_RATIO, 1.8f);
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_SLOW_TRACKING, 0.4f);
        } else if (type == BrushType::Calligraphy) {
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 2);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, -0.7f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 1.0f, 0.0f);
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, 0.0f);
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 2);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, 0.2f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 1.0f, 1.0f);
        } else if (type == BrushType::Watercolor) {
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 3);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, -0.6f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 0.6f, 0.0f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 2, 1.0f, 0.0f);
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, 0.0f);
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 3);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, 0.15f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 0.6f, 1.0f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 2, 1.0f, 1.0f);
        } else if (type == BrushType::OilBrush) {
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_SMUDGE, 0.25f);
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, 0.0f);
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 2);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, 0.08f);
            mypaint_brush_set_mapping_point(b, MYPAINT_BRUSH_SETTING_OPAQUE_MULTIPLY, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 1.0f, 1.0f);
        } else if (type == BrushType::Crayon) {
            for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
                mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_OFFSET_BY_RANDOM, static_cast<MyPaintBrushInput>(inp), 0);
            }
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OFFSET_BY_RANDOM, 0.35f);
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, 0.65f);
        }
    }
    return ok;
}

bool MyPaintEngine::loadEraserPreset(const std::string& mybJson) {
    if (!m_impl->eraserBrush) {
        m_impl->eraserBrush = mypaint_brush_new();
    }
    mypaint_brush_from_defaults(m_impl->eraserBrush);
    mypaint_brush_reset(m_impl->eraserBrush);
    const bool ok = mypaint_brush_from_string(m_impl->eraserBrush, mybJson.c_str());
    if (ok) {
        for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
            mypaint_brush_set_mapping_n(m_impl->eraserBrush, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, static_cast<MyPaintBrushInput>(inp), 0);
            mypaint_brush_set_mapping_n(m_impl->eraserBrush, MYPAINT_BRUSH_SETTING_OPAQUE, static_cast<MyPaintBrushInput>(inp), 0);
        }
        mypaint_brush_set_mapping_n(m_impl->eraserBrush, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 2);
        mypaint_brush_set_mapping_point(m_impl->eraserBrush, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 0, 0.0f, -0.8f);
        mypaint_brush_set_mapping_point(m_impl->eraserBrush, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, MYPAINT_BRUSH_INPUT_PRESSURE, 1, 1.0f, 0.0f);
    }
    return ok;
}

void MyPaintEngine::resetRng(BrushType type, uint32_t seed) {
    auto it = m_impl->brushes.find(type);
    if (it != m_impl->brushes.end() && it->second) {
        mypaint_brush_set_rng_seed(it->second, static_cast<long>(seed));
    }
}

void MyPaintEngine::setTouchMask(std::vector<uint8_t>* mask, int width, int height) {
    m_impl->surface.touchMask = mask;
    m_impl->surface.touchMaskW = mask ? width : 0;
    m_impl->surface.touchMaskH = mask ? height : 0;
}

Rect MyPaintEngine::beginStroke(Canvas& canvas, BrushType type, float x, float y, int size, float opacity, Color color, float pressure) {
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    const float radius = std::max(0.5f, static_cast<float>(size) * 0.5f);
    const float presetOpaque = presetOpaqueForBrush(type);
    const float effectiveOpaque = std::clamp(presetOpaque * opacity * (static_cast<float>(color.a) / 255.0f), 0.0f, 1.0f);

    m_impl->lastTargetX = x;
    m_impl->lastTargetY = y;
    m_impl->activeRadius = radius;
    m_impl->lastPressure = std::clamp(pressure, 0.01f, 1.0f);
    m_impl->surface.squareTip = false;

    if (effectiveOpaque <= 0.0f) {
        m_impl->activeOpacityZero = true;
        m_impl->surface.clearAccum();
        m_impl->surface.canvas = nullptr;
        return {0, 0, 0, 0};
    }

    m_impl->activeOpacityZero = false;
    m_impl->surface.canvas = &canvas;
    m_impl->surface.beginAccum(canvas);
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, std::log(radius));
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, effectiveOpaque);

    float h = 0.0f, s = 0.0f, v = 0.0f;
    rgbToHsv(static_cast<float>(color.r) / 255.0f, static_cast<float>(color.g) / 255.0f, static_cast<float>(color.b) / 255.0f, h, s, v);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_H, h);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_S, s);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_V, v);

    float xtilt = 0.0f, ytilt = 0.0f;
    tiltForBrush(type, xtilt, ytilt);
    const float effPressure = pressureForBrush(type) * m_impl->lastPressure;

    mypaint_brush_new_stroke(b);
    mypaint_brush_stroke_to(b, &m_impl->surface.parent, x, y, effPressure, xtilt, ytilt, 10.0);
    if (type == BrushType::Marker || type == BrushType::SimpleBrush || type == BrushType::Calligraphy) {
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, x, y, effPressure, xtilt, ytilt, 0.001);
    }
    if (!m_impl->surface.touched) {
        emitPointDab(b, m_impl->surface, x, y, radius, effPressure, xtilt, ytilt);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::strokeTo(Canvas& canvas, BrushType type, float x, float y, double dtime, float pressure) {
    if (m_impl->activeOpacityZero) {
        m_impl->lastTargetX = x;
        m_impl->lastTargetY = y;
        return {0, 0, 0, 0};
    }
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    m_impl->surface.squareTip = false;
    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    float xtilt = 0.0f, ytilt = 0.0f;
    tiltForBrush(type, xtilt, ytilt);
    m_impl->lastPressure = std::clamp(pressure, 0.01f, 1.0f);
    const float effPressure = pressureForBrush(type) * m_impl->lastPressure;

    const float prevX = m_impl->lastTargetX;
    const float prevY = m_impl->lastTargetY;
    const float dx = x - prevX;
    const float dy = y - prevY;
    const float dist = std::hypot(dx, dy);
    const int steps = std::clamp(static_cast<int>(std::ceil(dist / std::max(2.0f, m_impl->activeRadius))), 1, 32);
    const double safeDtime = std::clamp(dtime, 0.001, 0.25);
    const double stepDtime = std::clamp(safeDtime / static_cast<double>(steps), 0.001, 0.09);

    for (int i = 1; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, prevX + t * dx, prevY + t * dy, effPressure, xtilt, ytilt, stepDtime);
    }

    m_impl->lastTargetX = x;
    m_impl->lastTargetY = y;

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::endStroke(Canvas& canvas, BrushType type) {
    if (m_impl->activeOpacityZero) {
        m_impl->activeOpacityZero = false;
        m_impl->surface.clearAccum();
        return {0, 0, 0, 0};
    }
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        m_impl->surface.clearAccum();
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    m_impl->surface.squareTip = false;
    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    float xtilt = 0.0f, ytilt = 0.0f;
    tiltForBrush(type, xtilt, ytilt);
    const float effPressure = pressureForBrush(type) * m_impl->lastPressure;

    for (int iter = 0; iter < 8; ++iter) {
        const float curX = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_X);
        const float curY = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_Y);
        if (std::hypot(m_impl->lastTargetX - curX, m_impl->lastTargetY - curY) <= 0.1f) {
            break;
        }
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, m_impl->lastTargetX, m_impl->lastTargetY, effPressure, xtilt, ytilt, 0.04);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    m_impl->surface.clearAccum();
    return {roi.x, roi.y, roi.width, roi.height};
}

void MyPaintEngine::abortStroke() {
    m_impl->activeOpacityZero = false;
    m_impl->lastPressure = 1.0f;
    m_impl->eraseLastPressure = 1.0f;
    m_impl->surface.canvas = nullptr;
    m_impl->surface.squareTip = false;
    m_impl->surface.clearAccum();
}

Rect MyPaintEngine::strokeLine(Canvas& canvas, BrushType type, Point from, Point to, int size, float opacity, Color color) {
    const float fx0 = static_cast<float>(from.x) + 0.5f;
    const float fy0 = static_cast<float>(from.y) + 0.5f;
    const float fx1 = static_cast<float>(to.x) + 0.5f;
    const float fy1 = static_cast<float>(to.y) + 0.5f;

    Rect dirty = beginStroke(canvas, type, fx0, fy0, size, opacity, color);
    if (from.x != to.x || from.y != to.y) {
        const double dtime = std::clamp(static_cast<double>(std::hypot(fx1 - fx0, fy1 - fy0)) * 0.001, 0.01, 0.15);
        dirty = unionDirtyRect(dirty, strokeTo(canvas, type, fx1, fy1, dtime));
        dirty = unionDirtyRect(dirty, endStroke(canvas, type));
    } else {
        m_impl->surface.clearAccum();
    }
    return dirty;
}

Rect MyPaintEngine::strokePoint(Canvas& canvas, BrushType type, Point p, int size, float opacity, Color color) {
    const Rect dirty = beginStroke(canvas, type, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, size, opacity, color);
    m_impl->surface.clearAccum();
    return dirty;
}

Rect MyPaintEngine::beginEraseStroke(Canvas& canvas, float x, float y, int size, Color eraseColor, bool squareTip, float pressure) {
    if (!m_impl->eraserBrush) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = m_impl->eraserBrush;

    m_impl->eraseSquareTip = squareTip;
    m_impl->eraseLastPressure = std::clamp(pressure, 0.01f, 1.0f);
    m_impl->surface.squareTip = squareTip;
    m_impl->surface.canvas = &canvas;
    m_impl->surface.beginAccum(canvas);
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    const float radius = std::max(0.5f, static_cast<float>(size) * 0.5f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, std::log(radius));

    if (eraseColor.a == 0) {
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ERASER, 1.0f);
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, 1.0f);
    } else {
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ERASER, 0.0f);
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, static_cast<float>(eraseColor.a) / 255.0f);
        float h = 0.0f, s = 0.0f, v = 0.0f;
        rgbToHsv(static_cast<float>(eraseColor.r) / 255.0f,
                 static_cast<float>(eraseColor.g) / 255.0f,
                 static_cast<float>(eraseColor.b) / 255.0f, h, s, v);
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_H, h);
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_S, s);
        mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_V, v);
    }

    m_impl->eraseTargetX = x;
    m_impl->eraseTargetY = y;
    m_impl->eraseRadius = radius;

    mypaint_brush_new_stroke(b);
    mypaint_brush_stroke_to(b, &m_impl->surface.parent, x, y, m_impl->eraseLastPressure, 0.0f, 0.0f, 10.0);
    if (!m_impl->surface.touched) {
        emitPointDab(b, m_impl->surface, x, y, radius, m_impl->eraseLastPressure, 0.0f, 0.0f);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::eraseStrokeTo(Canvas& canvas, float x, float y, double dtime, float pressure) {
    if (!m_impl->eraserBrush) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = m_impl->eraserBrush;

    m_impl->eraseLastPressure = std::clamp(pressure, 0.01f, 1.0f);
    m_impl->surface.squareTip = m_impl->eraseSquareTip;
    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    const float prevX = m_impl->eraseTargetX;
    const float prevY = m_impl->eraseTargetY;
    const float dx = x - prevX;
    const float dy = y - prevY;
    const float dist = std::hypot(dx, dy);
    const int steps = std::clamp(static_cast<int>(std::ceil(dist / std::max(2.0f, m_impl->eraseRadius))), 1, 32);
    const double safeDtime = std::clamp(dtime, 0.001, 0.25);
    const double stepDtime = std::clamp(safeDtime / static_cast<double>(steps), 0.001, 0.09);

    for (int i = 1; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, prevX + t * dx, prevY + t * dy, m_impl->eraseLastPressure, 0.0f, 0.0f, stepDtime);
    }

    m_impl->eraseTargetX = x;
    m_impl->eraseTargetY = y;

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::endEraseStroke(Canvas& canvas) {
    if (!m_impl->eraserBrush) {
        m_impl->surface.clearAccum();
        m_impl->surface.squareTip = false;
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = m_impl->eraserBrush;

    m_impl->surface.squareTip = m_impl->eraseSquareTip;
    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    for (int iter = 0; iter < 8; ++iter) {
        const float curX = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_X);
        const float curY = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_Y);
        if (std::hypot(m_impl->eraseTargetX - curX, m_impl->eraseTargetY - curY) <= 0.1f) {
            break;
        }
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, m_impl->eraseTargetX, m_impl->eraseTargetY, m_impl->eraseLastPressure, 0.0f, 0.0f, 0.04);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    m_impl->surface.squareTip = false;
    m_impl->surface.clearAccum();
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::eraseLine(Canvas& canvas, Point from, Point to, int size, Color eraseColor, bool squareTip) {
    const float fx0 = static_cast<float>(from.x) + 0.5f;
    const float fy0 = static_cast<float>(from.y) + 0.5f;
    const float fx1 = static_cast<float>(to.x) + 0.5f;
    const float fy1 = static_cast<float>(to.y) + 0.5f;

    Rect dirty = beginEraseStroke(canvas, fx0, fy0, size, eraseColor, squareTip);
    if (from.x != to.x || from.y != to.y) {
        const double dtime = std::clamp(static_cast<double>(std::hypot(fx1 - fx0, fy1 - fy0)) * 0.001, 0.01, 0.15);
        dirty = unionDirtyRect(dirty, eraseStrokeTo(canvas, fx1, fy1, dtime));
        dirty = unionDirtyRect(dirty, endEraseStroke(canvas));
    } else {
        m_impl->surface.squareTip = false;
        m_impl->surface.clearAccum();
    }
    return dirty;
}

Rect MyPaintEngine::erasePoint(Canvas& canvas, Point p, int size, Color eraseColor, bool squareTip) {
    const Rect dirty = beginEraseStroke(
        canvas, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, size, eraseColor, squareTip);
    m_impl->surface.squareTip = false;
    m_impl->surface.clearAccum();
    return dirty;
}

Rect MyPaintEngine::drawDabDirect(Canvas& canvas, float x, float y, float radius, Color color,
                                  float opaque, float hardness, float alphaEraser,
                                  float aspectRatio, float angleDeg, float lockAlpha, float colorize) {
    m_impl->surface.clearAccum();
    m_impl->surface.squareTip = false;
    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);
    golden_surface_draw_dab(
        &m_impl->surface.parent, x, y, radius,
        static_cast<float>(color.r) / 255.0f,
        static_cast<float>(color.g) / 255.0f,
        static_cast<float>(color.b) / 255.0f,
        opaque, hardness, alphaEraser,
        aspectRatio, angleDeg, lockAlpha, colorize);
    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    m_impl->surface.canvas = nullptr;
    return {roi.x, roi.y, roi.width, roi.height};
}

} // namespace golden

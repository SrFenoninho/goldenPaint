#include "mypaint_engine.h"
#include "brush_presets_data.h"

extern "C" {
#include "mypaint-brush.h"
#include "mypaint-surface.h"
#include "mypaint-brush-settings.h"
}

#include <algorithm>
#include <cmath>
#include <map>
#include <iostream>

namespace golden {

namespace {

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

struct GoldenSurface {
    MyPaintSurface parent;
    Canvas* canvas{nullptr};
    int minX{1000000};
    int minY{1000000};
    int maxX{-1000000};
    int maxY{-1000000};
    bool touched{false};
    int maxDabs{0};
    int dabCount{0};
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
    const float angleRad = angle * (3.14159265358979323846f / 180.0f);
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

    bool modified = false;

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            const float yy = (static_cast<float>(py) + 0.5f) - y;
            const float xx = (static_cast<float>(px) + 0.5f) - x;
            const float yyr = (yy * cs - xx * sn) * aspect;
            const float xxr = yy * sn + xx * cs;
            const float rr = (yyr * yyr + xxr * xxr) * invR2;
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
            if (maskOpa * baseOpaque <= 0.0005f) continue;

            const Color dst = c.pixel(px, py);
            float pa = static_cast<float>(dst.a) / 255.0f;
            float pr = (static_cast<float>(dst.r) / 255.0f) * pa;
            float pg = (static_cast<float>(dst.g) / 255.0f) * pa;
            float pb = (static_cast<float>(dst.b) / 255.0f) * pa;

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
        const int px = std::clamp(static_cast<int>(std::floor(x)), 0, w - 1);
        const int py = std::clamp(static_cast<int>(std::floor(y)), 0, h - 1);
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
        s->minX = 1000000;
        s->minY = 1000000;
        s->maxX = -1000000;
        s->maxY = -1000000;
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
    float eraseTargetX{0.0f};
    float eraseTargetY{0.0f};
    float eraseRadius{2.0f};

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
    loadPreset(BrushType::SimpleBrush, presets::marker_json);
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
    mypaint_brush_reset(b);
    const bool ok = mypaint_brush_from_string(b, mybJson.c_str());
    if (ok) {
        for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
            mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, static_cast<MyPaintBrushInput>(inp), 0);
        }
        const float aa = mypaint_brush_get_base_value(b, MYPAINT_BRUSH_SETTING_ANTI_ALIASING);
        if (aa > 0.5f) {
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ANTI_ALIASING, 0.5f);
        }
        if (type == BrushType::Marker || type == BrushType::SimpleBrush) {
            for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
                mypaint_brush_set_mapping_n(b, MYPAINT_BRUSH_SETTING_ELLIPTICAL_DAB_RATIO, static_cast<MyPaintBrushInput>(inp), 0);
            }
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ELLIPTICAL_DAB_RATIO, 1.8f);
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_SLOW_TRACKING, 0.4f);
        } else if (type == BrushType::OilBrush) {
            mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_SMUDGE, 0.25f);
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
    mypaint_brush_reset(m_impl->eraserBrush);
    const bool ok = mypaint_brush_from_string(m_impl->eraserBrush, mybJson.c_str());
    if (ok) {
        for (int inp = 0; inp < MYPAINT_BRUSH_INPUTS_COUNT; ++inp) {
            mypaint_brush_set_mapping_n(m_impl->eraserBrush, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, static_cast<MyPaintBrushInput>(inp), 0);
        }
    }
    return ok;
}

Rect MyPaintEngine::beginStroke(Canvas& canvas, BrushType type, float x, float y, int size, float opacity, Color color) {
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    const float radius = std::max(0.5f, static_cast<float>(size) * 0.5f);
    const float presetOpaque = (type == BrushType::Crayon) ? 0.65f : 1.0f;
    const float effectiveOpaque = std::clamp(presetOpaque * opacity * (static_cast<float>(color.a) / 255.0f), 0.0f, 1.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, std::log(radius));
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, effectiveOpaque);

    float h = 0.0f, s = 0.0f, v = 0.0f;
    rgbToHsv(static_cast<float>(color.r) / 255.0f, static_cast<float>(color.g) / 255.0f, static_cast<float>(color.b) / 255.0f, h, s, v);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_H, h);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_S, s);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_V, v);

    float xtilt = 0.0f, ytilt = 0.0f;
    tiltForBrush(type, xtilt, ytilt);
    const float pressure = pressureForBrush(type);

    m_impl->lastTargetX = x;
    m_impl->lastTargetY = y;
    m_impl->activeRadius = radius;

    mypaint_brush_new_stroke(b);
    mypaint_brush_stroke_to(b, &m_impl->surface.parent, x, y, pressure, xtilt, ytilt, 10.0);
    if (type == BrushType::Marker || type == BrushType::SimpleBrush || type == BrushType::Calligraphy) {
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, x, y, pressure, xtilt, ytilt, 0.0001);
    }
    if (effectiveOpaque > 0.0f && !m_impl->surface.touched) {
        emitPointDab(b, m_impl->surface, x, y, radius, pressure, xtilt, ytilt);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::strokeTo(Canvas& canvas, BrushType type, float x, float y, double dtime) {
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    float xtilt = 0.0f, ytilt = 0.0f;
    tiltForBrush(type, xtilt, ytilt);
    const float pressure = pressureForBrush(type);

    const float prevX = m_impl->lastTargetX;
    const float prevY = m_impl->lastTargetY;
    const float dx = x - prevX;
    const float dy = y - prevY;
    const float dist = std::hypot(dx, dy);
    const int steps = std::max(1, static_cast<int>(std::ceil(dist / std::max(1.0f, m_impl->activeRadius * 0.5f))));
    const double safeDtime = std::max(0.0001, dtime);
    const double stepDtime = std::clamp(std::max(safeDtime / steps, static_cast<double>(dist / steps) * 0.004), 0.0001, 0.09);

    for (int i = 1; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, prevX + t * dx, prevY + t * dy, pressure, xtilt, ytilt, stepDtime);
    }

    m_impl->lastTargetX = x;
    m_impl->lastTargetY = y;

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::endStroke(Canvas& canvas, BrushType type) {
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    float xtilt = 0.0f, ytilt = 0.0f;
    tiltForBrush(type, xtilt, ytilt);
    const float pressure = pressureForBrush(type);

    for (int iter = 0; iter < 8; ++iter) {
        const float curX = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_X);
        const float curY = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_Y);
        if (std::hypot(m_impl->lastTargetX - curX, m_impl->lastTargetY - curY) <= 0.1f) {
            break;
        }
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, m_impl->lastTargetX, m_impl->lastTargetY, pressure, xtilt, ytilt, 0.04);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::strokeLine(Canvas& canvas, BrushType type, Point from, Point to, int size, float opacity, Color color) {
    const float fx0 = static_cast<float>(from.x) + 0.5f;
    const float fy0 = static_cast<float>(from.y) + 0.5f;
    const float fx1 = static_cast<float>(to.x) + 0.5f;
    const float fy1 = static_cast<float>(to.y) + 0.5f;

    Rect dirty = beginStroke(canvas, type, fx0, fy0, size, opacity, color);
    if (from.x != to.x || from.y != to.y) {
        const double dtime = std::max(0.01, std::hypot(fx1 - fx0, fy1 - fy0) * 0.005);
        dirty = unionDirtyRect(dirty, strokeTo(canvas, type, fx1, fy1, dtime));
        dirty = unionDirtyRect(dirty, endStroke(canvas, type));
    }
    return dirty;
}

Rect MyPaintEngine::strokePoint(Canvas& canvas, BrushType type, Point p, int size, float opacity, Color color) {
    return beginStroke(canvas, type, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, size, opacity, color);
}

Rect MyPaintEngine::beginEraseStroke(Canvas& canvas, float x, float y, int size) {
    if (!m_impl->eraserBrush) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = m_impl->eraserBrush;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    const float radius = std::max(0.5f, static_cast<float>(size) * 0.5f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, std::log(radius));
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, 1.0f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_ERASER, 1.0f);

    m_impl->eraseTargetX = x;
    m_impl->eraseTargetY = y;
    m_impl->eraseRadius = radius;

    mypaint_brush_new_stroke(b);
    mypaint_brush_stroke_to(b, &m_impl->surface.parent, x, y, 1.0f, 0.0f, 0.0f, 10.0);
    if (!m_impl->surface.touched) {
        emitPointDab(b, m_impl->surface, x, y, radius, 1.0f, 0.0f, 0.0f);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::eraseStrokeTo(Canvas& canvas, float x, float y, double dtime) {
    if (!m_impl->eraserBrush) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = m_impl->eraserBrush;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    const float prevX = m_impl->eraseTargetX;
    const float prevY = m_impl->eraseTargetY;
    const float dx = x - prevX;
    const float dy = y - prevY;
    const float dist = std::hypot(dx, dy);
    const int steps = std::max(1, static_cast<int>(std::ceil(dist / std::max(1.0f, m_impl->eraseRadius * 0.5f))));
    const double safeDtime = std::max(0.0001, dtime);
    const double stepDtime = std::clamp(std::max(safeDtime / steps, static_cast<double>(dist / steps) * 0.004), 0.0001, 0.09);

    for (int i = 1; i <= steps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(steps);
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, prevX + t * dx, prevY + t * dy, 1.0f, 0.0f, 0.0f, stepDtime);
    }

    m_impl->eraseTargetX = x;
    m_impl->eraseTargetY = y;

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::endEraseStroke(Canvas& canvas) {
    if (!m_impl->eraserBrush) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = m_impl->eraserBrush;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    for (int iter = 0; iter < 8; ++iter) {
        const float curX = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_X);
        const float curY = mypaint_brush_get_state(b, MYPAINT_BRUSH_STATE_Y);
        if (std::hypot(m_impl->eraseTargetX - curX, m_impl->eraseTargetY - curY) <= 0.1f) {
            break;
        }
        mypaint_brush_stroke_to(b, &m_impl->surface.parent, m_impl->eraseTargetX, m_impl->eraseTargetY, 1.0f, 0.0f, 0.0f, 0.04);
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::eraseLine(Canvas& canvas, Point from, Point to, int size) {
    const float fx0 = static_cast<float>(from.x) + 0.5f;
    const float fy0 = static_cast<float>(from.y) + 0.5f;
    const float fx1 = static_cast<float>(to.x) + 0.5f;
    const float fy1 = static_cast<float>(to.y) + 0.5f;

    Rect dirty = beginEraseStroke(canvas, fx0, fy0, size);
    if (from.x != to.x || from.y != to.y) {
        const double dtime = std::max(0.01, std::hypot(fx1 - fx0, fy1 - fy0) * 0.005);
        dirty = unionDirtyRect(dirty, eraseStrokeTo(canvas, fx1, fy1, dtime));
        dirty = unionDirtyRect(dirty, endEraseStroke(canvas));
    }
    return dirty;
}

Rect MyPaintEngine::erasePoint(Canvas& canvas, Point p, int size) {
    return beginEraseStroke(canvas, static_cast<float>(p.x) + 0.5f, static_cast<float>(p.y) + 0.5f, size);
}

Rect MyPaintEngine::drawDabDirect(Canvas& canvas, float x, float y, float radius, Color color,
                                  float opaque, float hardness, float alphaEraser,
                                  float aspectRatio, float angleDeg, float lockAlpha, float colorize) {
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
    return {roi.x, roi.y, roi.width, roi.height};
}

} // namespace golden

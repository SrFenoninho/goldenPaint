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
};

int golden_surface_draw_dab(
    MyPaintSurface *self,
    float x, float y,
    float radius,
    float color_r, float color_g, float color_b,
    float opaque, float hardness,
    float alpha_eraser,
    float /*aspect_ratio*/, float /*angle*/,
    float /*lock_alpha*/,
    float /*colorize*/)
{
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (!s || !s->canvas) return 0;
    Canvas& c = *(s->canvas);

    const float r = std::max(0.5f, radius);
    const int rCeil = static_cast<int>(std::ceil(r));
    const int cx = static_cast<int>(std::round(x));
    const int cy = static_cast<int>(std::round(y));

    const int x0 = std::clamp(cx - rCeil, 0, c.width() - 1);
    const int x1 = std::clamp(cx + rCeil, 0, c.width() - 1);
    const int y0 = std::clamp(cy - rCeil, 0, c.height() - 1);
    const int y1 = std::clamp(cy + rCeil, 0, c.height() - 1);

    if (x0 > x1 || y0 > y1) return 1;

    s->minX = std::min(s->minX, x0);
    s->minY = std::min(s->minY, y0);
    s->maxX = std::max(s->maxX, x1);
    s->maxY = std::max(s->maxY, y1);
    s->touched = true;

    const float r2 = r * r;
    const float baseOpaque = std::clamp(opaque, 0.0f, 1.0f);
    const uint8_t cr = static_cast<uint8_t>(std::clamp(std::round(color_r * 255.0f), 0.0f, 255.0f));
    const uint8_t cg = static_cast<uint8_t>(std::clamp(std::round(color_g * 255.0f), 0.0f, 255.0f));
    const uint8_t cb = static_cast<uint8_t>(std::clamp(std::round(color_b * 255.0f), 0.0f, 255.0f));

    for (int py = y0; py <= y1; ++py) {
        for (int px = x0; px <= x1; ++px) {
            const float dx = static_cast<float>(px) - x;
            const float dy = static_cast<float>(py) - y;
            const float dist2 = dx * dx + dy * dy;
            if (dist2 > r2) continue;

            const float dist = std::sqrt(dist2);
            float factor = 1.0f;
            if (hardness < 0.99f && r > 0.5f) {
                const float edge = hardness * r;
                if (dist > edge) {
                    factor = (r - dist) / (r - edge);
                }
            }
            const float dabAlpha = std::clamp(baseOpaque * factor, 0.0f, 1.0f);
            if (dabAlpha <= 0.001f) continue;

            Color dst = c.pixel(px, py);
            const float targetAlpha = std::clamp(alpha_eraser, 0.0f, 1.0f);
            if (targetAlpha <= 0.05f) {
                const float newA = static_cast<float>(dst.a) * (1.0f - dabAlpha);
                dst.a = static_cast<uint8_t>(std::clamp(std::round(newA), 0.0f, 255.0f));
                if (dst.a == 0) {
                    dst = {0, 0, 0, 0};
                }
                c.setPixel(px, py, dst);
            } else {
                const float sa = dabAlpha * targetAlpha;
                const float da = static_cast<float>(dst.a) / 255.0f;
                const float outA = sa + da * (1.0f - sa);
                if (outA > 0.0001f) {
                    const float outR = (static_cast<float>(cr) * sa + static_cast<float>(dst.r) * da * (1.0f - sa)) / outA;
                    const float outG = (static_cast<float>(cg) * sa + static_cast<float>(dst.g) * da * (1.0f - sa)) / outA;
                    const float outB = (static_cast<float>(cb) * sa + static_cast<float>(dst.b) * da * (1.0f - sa)) / outA;
                    c.setPixel(px, py, {
                        static_cast<uint8_t>(std::clamp(std::round(outR), 0.0f, 255.0f)),
                        static_cast<uint8_t>(std::clamp(std::round(outG), 0.0f, 255.0f)),
                        static_cast<uint8_t>(std::clamp(std::round(outB), 0.0f, 255.0f)),
                        static_cast<uint8_t>(std::clamp(std::round(outA * 255.0f), 0.0f, 255.0f))
                    });
                }
            }
        }
    }
    return 1;
}

void golden_surface_get_color(
    MyPaintSurface *self,
    float x, float y,
    float /*radius*/,
    float *color_r, float *color_g, float *color_b, float *color_a)
{
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (!s || !s->canvas) {
        *color_r = *color_g = *color_b = *color_a = 0.0f;
        return;
    }
    const int px = std::clamp(static_cast<int>(std::round(x)), 0, s->canvas->width() - 1);
    const int py = std::clamp(static_cast<int>(std::round(y)), 0, s->canvas->height() - 1);
    const Color c = s->canvas->pixel(px, py);
    *color_r = static_cast<float>(c.r) / 255.0f;
    *color_g = static_cast<float>(c.g) / 255.0f;
    *color_b = static_cast<float>(c.b) / 255.0f;
    *color_a = static_cast<float>(c.a) / 255.0f;
}

void golden_surface_begin_atomic(MyPaintSurface *self) {
    auto* s = reinterpret_cast<GoldenSurface*>(self);
    if (s) {
        s->minX = 1000000;
        s->minY = 1000000;
        s->maxX = -1000000;
        s->maxY = -1000000;
        s->touched = false;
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

} // namespace

struct MyPaintEngine::Impl {
    std::map<BrushType, MyPaintBrush*> brushes;
    MyPaintBrush* eraserBrush{nullptr};
    GoldenSurface surface;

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
    // Carregamento automatico das predefinicoes integradas no arranque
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
    return mypaint_brush_from_string(b, mybJson.c_str());
}

bool MyPaintEngine::loadEraserPreset(const std::string& mybJson) {
    if (!m_impl->eraserBrush) {
        m_impl->eraserBrush = mypaint_brush_new();
    }
    mypaint_brush_reset(m_impl->eraserBrush);
    return mypaint_brush_from_string(m_impl->eraserBrush, mybJson.c_str());
}

Rect MyPaintEngine::strokeLine(Canvas& canvas, BrushType type, Point from, Point to, int size, float opacity, Color color) {
    auto it = m_impl->brushes.find(type);
    if (it == m_impl->brushes.end() || !it->second) {
        return {0, 0, 0, 0};
    }
    MyPaintBrush* b = it->second;

    m_impl->surface.canvas = &canvas;
    mypaint_surface_begin_atomic(&m_impl->surface.parent);

    // Ajuste dos parametros dinamicos
    const float radius = std::max(0.5f, static_cast<float>(size) * 0.5f);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_RADIUS_LOGARITHMIC, std::log(radius));
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_OPAQUE, std::clamp(opacity, 0.0f, 1.0f));

    float h = 0.0f, s = 0.0f, v = 0.0f;
    rgbToHsv(static_cast<float>(color.r) / 255.0f, static_cast<float>(color.g) / 255.0f, static_cast<float>(color.b) / 255.0f, h, s, v);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_H, h);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_S, s);
    mypaint_brush_set_base_value(b, MYPAINT_BRUSH_SETTING_COLOR_V, v);

    mypaint_brush_new_stroke(b);
    mypaint_brush_stroke_to(b, &m_impl->surface.parent, static_cast<float>(from.x), static_cast<float>(from.y), 1.0f, 0.0f, 0.0f, 0.1);

    if (from.x != to.x || from.y != to.y) {
        const float dx = static_cast<float>(to.x - from.x);
        const float dy = static_cast<float>(to.y - from.y);
        const float dist = std::hypot(dx, dy);
        const int steps = std::max(1, static_cast<int>(std::ceil(dist / std::max(1.0f, radius * 0.5f))));
        for (int i = 1; i <= steps; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(steps);
            const float cx = static_cast<float>(from.x) + t * dx;
            const float cy = static_cast<float>(from.y) + t * dy;
            mypaint_brush_stroke_to(b, &m_impl->surface.parent, cx, cy, 1.0f, 0.0f, 0.0f, 0.02);
        }
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::strokePoint(Canvas& canvas, BrushType type, Point p, int size, float opacity, Color color) {
    return strokeLine(canvas, type, p, p, size, opacity, color);
}

Rect MyPaintEngine::eraseLine(Canvas& canvas, Point from, Point to, int size) {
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

    mypaint_brush_new_stroke(b);
    mypaint_brush_stroke_to(b, &m_impl->surface.parent, static_cast<float>(from.x), static_cast<float>(from.y), 1.0f, 0.0f, 0.0f, 0.1);

    if (from.x != to.x || from.y != to.y) {
        const float dx = static_cast<float>(to.x - from.x);
        const float dy = static_cast<float>(to.y - from.y);
        const float dist = std::hypot(dx, dy);
        const int steps = std::max(1, static_cast<int>(std::ceil(dist / std::max(1.0f, radius * 0.5f))));
        for (int i = 1; i <= steps; ++i) {
            const float t = static_cast<float>(i) / static_cast<float>(steps);
            const float cx = static_cast<float>(from.x) + t * dx;
            const float cy = static_cast<float>(from.y) + t * dy;
            mypaint_brush_stroke_to(b, &m_impl->surface.parent, cx, cy, 1.0f, 0.0f, 0.0f, 0.02);
        }
    }

    MyPaintRectangle roi;
    mypaint_surface_end_atomic(&m_impl->surface.parent, &roi);
    return {roi.x, roi.y, roi.width, roi.height};
}

Rect MyPaintEngine::erasePoint(Canvas& canvas, Point p, int size) {
    return eraseLine(canvas, p, p, size);
}

} // namespace golden

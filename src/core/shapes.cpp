#include "golden/shapes.h"
#include "golden/selection.h"
#include "plutovg.h"

#include <algorithm>
#include <cmath>

namespace golden {

bool isOpenLineOrCurve(ShapeType type) {
    return type == ShapeType::Line ||
           type == ShapeType::QuadraticCurve ||
           type == ShapeType::CubicCurve ||
           type == ShapeType::ArrowLine;
}

namespace {

void resolveLinePoints(const ShapeParams& p, PointF& out0, PointF& out1, PointF& out2, PointF& out3) {
    if (p.useExplicitPoints) {
        out0 = p.p0;
        out1 = p.p1;
        out2 = p.p2;
        out3 = p.p3;
        return;
    }

    const float x = p.x;
    const float y = p.y;
    const float w = p.width;
    const float h = p.height;

    switch (p.type) {
    case ShapeType::Line:
    case ShapeType::ArrowLine:
        out0 = {x, y + h};
        out1 = {x + w, y};
        break;
    case ShapeType::QuadraticCurve:
        out0 = {x, y + h};
        out1 = {x + w * 0.5f, y};
        out2 = {x + w, y + h};
        break;
    case ShapeType::CubicCurve:
        out0 = {x, y + h * 0.5f};
        out1 = {x + w * 0.33f, y};
        out2 = {x + w * 0.67f, y + h};
        out3 = {x + w, y + h * 0.5f};
        break;
    default:
        break;
    }
}

PointF shapeRotationCenter(const ShapeParams& p) {
    if (isOpenLineOrCurve(p.type) && p.useExplicitPoints) {
        if (p.type == ShapeType::Line || p.type == ShapeType::ArrowLine) {
            return {(p.p0.x + p.p1.x) * 0.5f, (p.p0.y + p.p1.y) * 0.5f};
        }
        if (p.type == ShapeType::QuadraticCurve) {
            return {(p.p0.x + p.p2.x) * 0.5f, (p.p0.y + p.p2.y) * 0.5f};
        }
        return {(p.p0.x + p.p3.x) * 0.5f, (p.p0.y + p.p3.y) * 0.5f};
    }
    return {p.x + p.width * 0.5f, p.y + p.height * 0.5f};
}

void buildRegularPolygon(plutovg_canvas_t* c, float cx, float cy, float rx, float ry, int sides) {
    for (int i = 0; i < sides; ++i) {
        const float angle = -PLUTOVG_HALF_PI + static_cast<float>(i) * (PLUTOVG_TWO_PI / static_cast<float>(sides));
        const float px = cx + rx * std::cos(angle);
        const float py = cy + ry * std::sin(angle);
        if (i == 0) {
            plutovg_canvas_move_to(c, px, py);
        } else {
            plutovg_canvas_line_to(c, px, py);
        }
    }
    plutovg_canvas_close_path(c);
}

void buildShapePath(plutovg_canvas_t* c, const ShapeParams& p) {
    plutovg_canvas_new_path(c);

    const float x = p.x;
    const float y = p.y;
    const float w = std::max(0.5f, p.width);
    const float h = std::max(0.5f, p.height);
    const float cx = x + w * 0.5f;
    const float cy = y + h * 0.5f;
    const float rx = w * 0.5f;
    const float ry = h * 0.5f;

    PointF q0, q1, q2, q3;
    if (isOpenLineOrCurve(p.type)) {
        resolveLinePoints(p, q0, q1, q2, q3);
    }

    switch (p.type) {
    case ShapeType::Line:
        plutovg_canvas_move_to(c, q0.x, q0.y);
        plutovg_canvas_line_to(c, q1.x, q1.y);
        break;

    case ShapeType::QuadraticCurve:
        plutovg_canvas_move_to(c, q0.x, q0.y);
        plutovg_canvas_quad_to(c, q1.x, q1.y, q2.x, q2.y);
        break;

    case ShapeType::CubicCurve:
        plutovg_canvas_move_to(c, q0.x, q0.y);
        plutovg_canvas_cubic_to(c, q1.x, q1.y, q2.x, q2.y, q3.x, q3.y);
        break;

    case ShapeType::ArrowLine: {
        plutovg_canvas_move_to(c, q0.x, q0.y);
        plutovg_canvas_line_to(c, q1.x, q1.y);
        const float dx = q1.x - q0.x;
        const float dy = q1.y - q0.y;
        const float len = std::hypot(dx, dy);
        if (len > 0.001f) {
            const float ux = dx / len;
            const float uy = dy / len;
            const float nx = -uy;
            const float ny = ux;
            const float headLen = std::clamp(p.strokeWidth * 3.5f, 8.0f, std::max(8.0f, len * 0.45f));
            const float headHalfW = headLen * 0.55f;
            const float bx = q1.x - ux * headLen;
            const float by = q1.y - uy * headLen;
            plutovg_canvas_move_to(c, bx + nx * headHalfW, by + ny * headHalfW);
            plutovg_canvas_line_to(c, q1.x, q1.y);
            plutovg_canvas_line_to(c, bx - nx * headHalfW, by - ny * headHalfW);
        }
        break;
    }

    case ShapeType::Rectangle:
        plutovg_canvas_rect(c, x, y, w, h);
        break;

    case ShapeType::RoundedRectangle: {
        const float rad = std::min(w, h) * 0.22f;
        plutovg_canvas_round_rect(c, x, y, w, h, rad, rad);
        break;
    }

    case ShapeType::Ellipse:
        plutovg_canvas_ellipse(c, cx, cy, rx, ry);
        break;

    case ShapeType::Triangle:
        plutovg_canvas_move_to(c, cx, y);
        plutovg_canvas_line_to(c, x + w, y + h);
        plutovg_canvas_line_to(c, x, y + h);
        plutovg_canvas_close_path(c);
        break;

    case ShapeType::Pentagon:
        buildRegularPolygon(c, cx, cy, rx, ry, 5);
        break;

    case ShapeType::Hexagon:
        buildRegularPolygon(c, cx, cy, rx, ry, 6);
        break;

    case ShapeType::Star: {
        constexpr float innerRatio = 0.38196601f;
        for (int i = 0; i < 10; ++i) {
            const float angle = -PLUTOVG_HALF_PI + static_cast<float>(i) * (PLUTOVG_PI / 5.0f);
            const float scale = (i % 2 == 0) ? 1.0f : innerRatio;
            const float px = cx + rx * scale * std::cos(angle);
            const float py = cy + ry * scale * std::sin(angle);
            if (i == 0) {
                plutovg_canvas_move_to(c, px, py);
            } else {
                plutovg_canvas_line_to(c, px, py);
            }
        }
        plutovg_canvas_close_path(c);
        break;
    }

    case ShapeType::ArrowRight: {
        const float shaftTop = y + h * 0.28f;
        const float shaftBot = y + h * 0.72f;
        const float headBase = x + w * 0.55f;
        plutovg_canvas_move_to(c, x, shaftTop);
        plutovg_canvas_line_to(c, headBase, shaftTop);
        plutovg_canvas_line_to(c, headBase, y);
        plutovg_canvas_line_to(c, x + w, cy);
        plutovg_canvas_line_to(c, headBase, y + h);
        plutovg_canvas_line_to(c, headBase, shaftBot);
        plutovg_canvas_line_to(c, x, shaftBot);
        plutovg_canvas_close_path(c);
        break;
    }

    case ShapeType::ArrowLeft: {
        const float shaftTop = y + h * 0.28f;
        const float shaftBot = y + h * 0.72f;
        const float headBase = x + w * 0.45f;
        plutovg_canvas_move_to(c, x + w, shaftTop);
        plutovg_canvas_line_to(c, headBase, shaftTop);
        plutovg_canvas_line_to(c, headBase, y);
        plutovg_canvas_line_to(c, x, cy);
        plutovg_canvas_line_to(c, headBase, y + h);
        plutovg_canvas_line_to(c, headBase, shaftBot);
        plutovg_canvas_line_to(c, x + w, shaftBot);
        plutovg_canvas_close_path(c);
        break;
    }

    case ShapeType::ArrowUp: {
        const float shaftL = x + w * 0.28f;
        const float shaftR = x + w * 0.72f;
        const float headBase = y + h * 0.45f;
        plutovg_canvas_move_to(c, shaftL, y + h);
        plutovg_canvas_line_to(c, shaftL, headBase);
        plutovg_canvas_line_to(c, x, headBase);
        plutovg_canvas_line_to(c, cx, y);
        plutovg_canvas_line_to(c, x + w, headBase);
        plutovg_canvas_line_to(c, shaftR, headBase);
        plutovg_canvas_line_to(c, shaftR, y + h);
        plutovg_canvas_close_path(c);
        break;
    }

    case ShapeType::ArrowDown: {
        const float shaftL = x + w * 0.28f;
        const float shaftR = x + w * 0.72f;
        const float headBase = y + h * 0.55f;
        plutovg_canvas_move_to(c, shaftL, y);
        plutovg_canvas_line_to(c, shaftL, headBase);
        plutovg_canvas_line_to(c, x, headBase);
        plutovg_canvas_line_to(c, cx, y + h);
        plutovg_canvas_line_to(c, x + w, headBase);
        plutovg_canvas_line_to(c, shaftR, headBase);
        plutovg_canvas_line_to(c, shaftR, y);
        plutovg_canvas_close_path(c);
        break;
    }

    case ShapeType::Heart:
        plutovg_canvas_move_to(c, cx, y + 0.28f * h);
        plutovg_canvas_cubic_to(c, cx - 0.12f * w, y, x, y, x, y + 0.36f * h);
        plutovg_canvas_cubic_to(c, x, y + 0.65f * h, cx - 0.15f * w, y + 0.82f * h, cx, y + h);
        plutovg_canvas_cubic_to(c, cx + 0.15f * w, y + 0.82f * h, x + w, y + 0.65f * h, x + w, y + 0.36f * h);
        plutovg_canvas_cubic_to(c, x + w, y, cx + 0.12f * w, y, cx, y + 0.28f * h);
        plutovg_canvas_close_path(c);
        break;

    case ShapeType::SpeechBubble: {
        const float bodyH = h * 0.76f;
        const float bot = y + bodyH;
        const float r = std::min(w, bodyH) * 0.18f;
        const float tailRight = std::min(x + w - r, x + w * 0.44f);
        const float tailLeft = std::max(x + r, x + w * 0.24f);
        const float tailTipX = x + w * 0.20f;
        const float tailTipY = y + h;

        plutovg_canvas_move_to(c, x + r, y);
        plutovg_canvas_line_to(c, x + w - r, y);
        plutovg_canvas_quad_to(c, x + w, y, x + w, y + r);
        plutovg_canvas_line_to(c, x + w, bot - r);
        plutovg_canvas_quad_to(c, x + w, bot, x + w - r, bot);
        plutovg_canvas_line_to(c, tailRight, bot);
        plutovg_canvas_line_to(c, tailTipX, tailTipY);
        plutovg_canvas_line_to(c, tailLeft, bot);
        plutovg_canvas_line_to(c, x + r, bot);
        plutovg_canvas_quad_to(c, x, bot, x, bot - r);
        plutovg_canvas_line_to(c, x, y + r);
        plutovg_canvas_quad_to(c, x, y, x + r, y);
        plutovg_canvas_close_path(c);
        break;
    }
    }
}

void drawShapeOnPluto(plutovg_canvas_t* pluto, const ShapeParams& params, float offsetX, float offsetY) {
    plutovg_canvas_save(pluto);
    plutovg_canvas_translate(pluto, -offsetX, -offsetY);

    if (std::abs(params.rotationDeg) > 1e-4f) {
        const PointF center = shapeRotationCenter(params);
        plutovg_canvas_translate(pluto, center.x, center.y);
        plutovg_canvas_rotate(pluto, PLUTOVG_DEG2RAD(params.rotationDeg));
        plutovg_canvas_translate(pluto, -center.x, -center.y);
    }

    buildShapePath(pluto, params);

    const bool canFill = !isOpenLineOrCurve(params.type) &&
                         params.hasFill &&
                         params.fillOpacity > 0.0f &&
                         params.fillColor.a > 0;

    const bool canStroke = params.hasStroke &&
                           params.strokeWidth > 0.0f &&
                           params.strokeOpacity > 0.0f &&
                           params.strokeColor.a > 0;

    if (canFill) {
        const float fa = std::clamp(params.fillOpacity, 0.0f, 1.0f) * (static_cast<float>(params.fillColor.a) / 255.0f);
        plutovg_canvas_set_rgba(pluto,
                                static_cast<float>(params.fillColor.r) / 255.0f,
                                static_cast<float>(params.fillColor.g) / 255.0f,
                                static_cast<float>(params.fillColor.b) / 255.0f,
                                fa);
        if (canStroke) {
            plutovg_canvas_fill_preserve(pluto);
        } else {
            plutovg_canvas_fill(pluto);
        }
    }

    if (canStroke) {
        const float sa = std::clamp(params.strokeOpacity, 0.0f, 1.0f) * (static_cast<float>(params.strokeColor.a) / 255.0f);
        plutovg_canvas_set_rgba(pluto,
                                static_cast<float>(params.strokeColor.r) / 255.0f,
                                static_cast<float>(params.strokeColor.g) / 255.0f,
                                static_cast<float>(params.strokeColor.b) / 255.0f,
                                sa);
        plutovg_canvas_set_line_width(pluto, params.strokeWidth);
        plutovg_canvas_set_line_join(pluto, isOpenLineOrCurve(params.type) ? PLUTOVG_LINE_JOIN_ROUND : PLUTOVG_LINE_JOIN_MITER);
        plutovg_canvas_set_line_cap(pluto, isOpenLineOrCurve(params.type) ? PLUTOVG_LINE_CAP_ROUND : PLUTOVG_LINE_CAP_BUTT);
        plutovg_canvas_stroke(pluto);
    }

    plutovg_canvas_restore(pluto);
}

Rect estimateShapeBounds(const ShapeParams& p) {
    float minX = p.x;
    float minY = p.y;
    float maxX = p.x + std::max(1.0f, p.width);
    float maxY = p.y + std::max(1.0f, p.height);

    if (isOpenLineOrCurve(p.type) && p.useExplicitPoints) {
        minX = std::min(p.p0.x, p.p1.x);
        maxX = std::max(p.p0.x, p.p1.x);
        minY = std::min(p.p0.y, p.p1.y);
        maxY = std::max(p.p0.y, p.p1.y);
        if (p.type == ShapeType::QuadraticCurve || p.type == ShapeType::CubicCurve) {
            minX = std::min(minX, p.p2.x);
            maxX = std::max(maxX, p.p2.x);
            minY = std::min(minY, p.p2.y);
            maxY = std::max(maxY, p.p2.y);
        }
        if (p.type == ShapeType::CubicCurve) {
            minX = std::min(minX, p.p3.x);
            maxX = std::max(maxX, p.p3.x);
            minY = std::min(minY, p.p3.y);
            maxY = std::max(maxY, p.p3.y);
        }
    }

    const float cx = (minX + maxX) * 0.5f;
    const float cy = (minY + maxY) * 0.5f;
    const float halfDiag = 0.5f * std::hypot(maxX - minX, maxY - minY);
    const float margin = std::max(8.0f, p.strokeWidth * 4.0f + 8.0f);
    const float ext = (std::abs(p.rotationDeg) > 1e-4f) ? (halfDiag + margin) : margin;

    if (std::abs(p.rotationDeg) > 1e-4f) {
        const int x0 = static_cast<int>(std::floor(cx - ext));
        const int y0 = static_cast<int>(std::floor(cy - ext));
        const int x1 = static_cast<int>(std::ceil(cx + ext));
        const int y1 = static_cast<int>(std::ceil(cy + ext));
        return {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
    }

    const int x0 = static_cast<int>(std::floor(minX - margin));
    const int y0 = static_cast<int>(std::floor(minY - margin));
    const int x1 = static_cast<int>(std::ceil(maxX + margin));
    const int y1 = static_cast<int>(std::ceil(maxY + margin));
    return {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
}

} // namespace

std::vector<uint8_t> renderShapeToRgba(int surfaceWidth, int surfaceHeight, const ShapeParams& params) {
    if (surfaceWidth <= 0 || surfaceHeight <= 0) {
        return {};
    }

    plutovg_surface_t* surface = plutovg_surface_create(surfaceWidth, surfaceHeight);
    if (!surface) {
        return {};
    }

    plutovg_canvas_t* pluto = plutovg_canvas_create(surface);
    if (!pluto) {
        plutovg_surface_destroy(surface);
        return {};
    }

    drawShapeOnPluto(pluto, params, 0.0f, 0.0f);

    std::vector<uint8_t> rgba(static_cast<size_t>(surfaceWidth) * static_cast<size_t>(surfaceHeight) * 4, 0);
    plutovg_convert_argb_to_rgba(
        rgba.data(),
        plutovg_surface_get_data(surface),
        surfaceWidth,
        surfaceHeight,
        plutovg_surface_get_stride(surface));

    plutovg_canvas_destroy(pluto);
    plutovg_surface_destroy(surface);
    return rgba;
}

Rect stampShape(Canvas& canvas, const ShapeParams& params) {
    const Rect est = estimateShapeBounds(params);
    const Rect clipped = intersectWithCanvas(est, canvas.width(), canvas.height());
    if (clipped.isEmpty()) {
        return {0, 0, 0, 0};
    }

    plutovg_surface_t* surface = plutovg_surface_create(clipped.width, clipped.height);
    if (!surface) {
        return {0, 0, 0, 0};
    }

    plutovg_canvas_t* pluto = plutovg_canvas_create(surface);
    if (!pluto) {
        plutovg_surface_destroy(surface);
        return {0, 0, 0, 0};
    }

    drawShapeOnPluto(pluto, params, static_cast<float>(clipped.x), static_cast<float>(clipped.y));

    std::vector<uint8_t> rgba(static_cast<size_t>(clipped.width) * static_cast<size_t>(clipped.height) * 4, 0);
    plutovg_convert_argb_to_rgba(
        rgba.data(),
        plutovg_surface_get_data(surface),
        clipped.width,
        clipped.height,
        plutovg_surface_get_stride(surface));

    plutovg_canvas_destroy(pluto);
    plutovg_surface_destroy(surface);

    pasteBlock(canvas, clipped.x, clipped.y, clipped.width, clipped.height, rgba, true);
    return clipped;
}

} // namespace golden


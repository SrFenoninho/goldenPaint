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

    const float margin = std::max(8.0f, p.strokeWidth * 5.0f + 8.0f);

    if (std::abs(p.rotationDeg) > 1e-4f) {
        const PointF center = shapeRotationCenter(p);
        const float rad = PLUTOVG_DEG2RAD(p.rotationDeg);
        const float cs = std::cos(rad);
        const float sn = std::sin(rad);
        const PointF corners[4] = {
            {minX, minY}, {maxX, minY}, {maxX, maxY}, {minX, maxY}
        };
        float rMinX = 0.0f;
        float rMaxX = 0.0f;
        float rMinY = 0.0f;
        float rMaxY = 0.0f;
        for (int i = 0; i < 4; ++i) {
            const float dx = corners[i].x - center.x;
            const float dy = corners[i].y - center.y;
            const float rx = center.x + dx * cs - dy * sn;
            const float ry = center.y + dx * sn + dy * cs;
            if (i == 0) {
                rMinX = rMaxX = rx;
                rMinY = rMaxY = ry;
            } else {
                rMinX = std::min(rMinX, rx);
                rMaxX = std::max(rMaxX, rx);
                rMinY = std::min(rMinY, ry);
                rMaxY = std::max(rMaxY, ry);
            }
        }
        const int x0 = static_cast<int>(std::floor(rMinX - margin));
        const int y0 = static_cast<int>(std::floor(rMinY - margin));
        const int x1 = static_cast<int>(std::ceil(rMaxX + margin));
        const int y1 = static_cast<int>(std::ceil(rMaxY + margin));
        return {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
    }

    const int x0 = static_cast<int>(std::floor(minX - margin));
    const int y0 = static_cast<int>(std::floor(minY - margin));
    const int x1 = static_cast<int>(std::ceil(maxX + margin));
    const int y1 = static_cast<int>(std::ceil(maxY + margin));
    return {x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0)};
}

void putPixelRgbaOver(std::vector<uint8_t>& buf, int w, int h, int x, int y, Color src) {
    if (x < 0 || x >= w || y < 0 || y >= h || src.a == 0) {
        return;
    }
    const size_t idx = (static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)) * 4ULL;
    if (src.a == 255 || buf[idx + 3] == 0) {
        buf[idx] = src.r;
        buf[idx + 1] = src.g;
        buf[idx + 2] = src.b;
        buf[idx + 3] = src.a;
        return;
    }
    const float sa = static_cast<float>(src.a) / 255.0f;
    const float da = static_cast<float>(buf[idx + 3]) / 255.0f;
    const float outA = sa + da * (1.0f - sa);
    if (outA <= 0.0001f) {
        buf[idx] = buf[idx + 1] = buf[idx + 2] = buf[idx + 3] = 0;
        return;
    }
    const float r = (static_cast<float>(src.r) * sa + static_cast<float>(buf[idx]) * da * (1.0f - sa)) / outA;
    const float g = (static_cast<float>(src.g) * sa + static_cast<float>(buf[idx + 1]) * da * (1.0f - sa)) / outA;
    const float b = (static_cast<float>(src.b) * sa + static_cast<float>(buf[idx + 2]) * da * (1.0f - sa)) / outA;
    buf[idx] = static_cast<uint8_t>(std::clamp(std::round(r), 0.0f, 255.0f));
    buf[idx + 1] = static_cast<uint8_t>(std::clamp(std::round(g), 0.0f, 255.0f));
    buf[idx + 2] = static_cast<uint8_t>(std::clamp(std::round(b), 0.0f, 255.0f));
    buf[idx + 3] = static_cast<uint8_t>(std::clamp(std::round(outA * 255.0f), 0.0f, 255.0f));
}

std::vector<uint8_t> renderPixelPerfectShapeRgba(int surfaceWidth, int surfaceHeight, const ShapeParams& params, float offsetX, float offsetY) {
    std::vector<uint8_t> rgba(static_cast<size_t>(surfaceWidth) * static_cast<size_t>(surfaceHeight) * 4ULL, 0);

    const uint8_t fillAlpha = static_cast<uint8_t>(
        std::clamp(std::round(std::clamp(params.fillOpacity, 0.0f, 1.0f) * static_cast<float>(params.fillColor.a)), 0.0f, 255.0f));
    const uint8_t strokeAlpha = static_cast<uint8_t>(
        std::clamp(std::round(std::clamp(params.strokeOpacity, 0.0f, 1.0f) * static_cast<float>(params.strokeColor.a)), 0.0f, 255.0f));

    const bool canFill = !isOpenLineOrCurve(params.type) && params.hasFill && fillAlpha > 0;
    const bool canStroke = params.hasStroke && params.strokeWidth > 0.0f && strokeAlpha > 0;
    if (!canFill && !canStroke) {
        return rgba;
    }

    const Color fillPixel{params.fillColor.r, params.fillColor.g, params.fillColor.b, fillAlpha};
    const Color strokePixel{params.strokeColor.r, params.strokeColor.g, params.strokeColor.b, strokeAlpha};

    const bool useIntegerPrimitive =
        (std::abs(params.rotationDeg) <= 1e-4f) &&
        (params.type == ShapeType::Line || params.type == ShapeType::Rectangle || params.type == ShapeType::Ellipse);

    if (useIntegerPrimitive) {
        const int offX = static_cast<int>(std::lround(offsetX));
        const int offY = static_cast<int>(std::lround(offsetY));
        const int sw = std::max(1, static_cast<int>(std::lround(params.strokeWidth)));
        const int halfSw = sw / 2;

        auto stampStrokeMask = [&](std::vector<uint8_t>& strokeMask, int cx, int cy, bool flipX, bool flipY) {
            for (int dy = 0; dy < sw; ++dy) {
                for (int dx = 0; dx < sw; ++dx) {
                    if (sw >= 3) {
                        const int cx2 = 2 * dx + 1 - sw;
                        const int cy2 = 2 * dy + 1 - sw;
                        if (cx2 * cx2 + cy2 * cy2 > sw * sw) {
                            continue;
                        }
                    }
                    const int px = flipX ? (cx + halfSw - dx) : (cx - halfSw + dx);
                    const int py = flipY ? (cy + halfSw - dy) : (cy - halfSw + dy);
                    if (px >= 0 && px < surfaceWidth && py >= 0 && py < surfaceHeight) {
                        strokeMask[static_cast<size_t>(py) * static_cast<size_t>(surfaceWidth) + static_cast<size_t>(px)] = 1;
                    }
                }
            }
        };

        if (params.type == ShapeType::Line) {
            if (!canStroke) {
                return rgba;
            }
            PointF q0, q1, q2, q3;
            resolveLinePoints(params, q0, q1, q2, q3);
            int x0 = static_cast<int>(std::lround(q0.x)) - offX;
            int y0 = static_cast<int>(std::lround(q0.y)) - offY;
            const int x1 = static_cast<int>(std::lround(q1.x)) - offX;
            const int y1 = static_cast<int>(std::lround(q1.y)) - offY;

            std::vector<uint8_t> strokeMask(static_cast<size_t>(surfaceWidth) * static_cast<size_t>(surfaceHeight), 0);
            const int dx = std::abs(x1 - x0);
            const int dy = -std::abs(y1 - y0);
            const int sx = x0 < x1 ? 1 : -1;
            const int sy = y0 < y1 ? 1 : -1;
            int err = dx + dy;
            while (true) {
                stampStrokeMask(strokeMask, x0, y0, false, false);
                if (x0 == x1 && y0 == y1) {
                    break;
                }
                const int e2 = 2 * err;
                if (e2 >= dy) {
                    err += dy;
                    x0 += sx;
                }
                if (e2 <= dx) {
                    err += dx;
                    y0 += sy;
                }
            }
            for (int y = 0; y < surfaceHeight; ++y) {
                for (int x = 0; x < surfaceWidth; ++x) {
                    if (strokeMask[static_cast<size_t>(y) * static_cast<size_t>(surfaceWidth) + static_cast<size_t>(x)]) {
                        putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, strokePixel);
                    }
                }
            }
            return rgba;
        }

        if (params.type == ShapeType::Rectangle) {
            const int rx0 = static_cast<int>(std::lround(params.x)) - offX;
            const int ry0 = static_cast<int>(std::lround(params.y)) - offY;
            const int rx1 = std::max(rx0, static_cast<int>(std::lround(params.x + params.width)) - 1 - offX);
            const int ry1 = std::max(ry0, static_cast<int>(std::lround(params.y + params.height)) - 1 - offY);

            if (canFill) {
                const int cy0 = std::max(0, ry0);
                const int cy1 = std::min(surfaceHeight - 1, ry1);
                const int cx0 = std::max(0, rx0);
                const int cx1 = std::min(surfaceWidth - 1, rx1);
                for (int y = cy0; y <= cy1; ++y) {
                    for (int x = cx0; x <= cx1; ++x) {
                        putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, fillPixel);
                    }
                }
            }
            if (canStroke) {
                const int outPad = sw / 2;
                const int sx0 = rx0 - outPad;
                const int sy0 = ry0 - outPad;
                const int sx1 = rx1 + outPad;
                const int sy1 = ry1 + outPad;
                const int topEnd = std::min(sy1, sy0 + sw - 1);
                const int botStart = std::max(sy0, sy1 - sw + 1);
                const int leftEnd = std::min(sx1, sx0 + sw - 1);
                const int rightStart = std::max(sx0, sx1 - sw + 1);
                const int cy0 = std::max(0, sy0);
                const int cy1 = std::min(surfaceHeight - 1, sy1);
                const int cx0 = std::max(0, sx0);
                const int cx1 = std::min(surfaceWidth - 1, sx1);
                for (int y = cy0; y <= cy1; ++y) {
                    if (y <= topEnd || y >= botStart) {
                        for (int x = cx0; x <= cx1; ++x) {
                            putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, strokePixel);
                        }
                    } else {
                        const int lx1 = std::min(cx1, leftEnd);
                        for (int x = cx0; x <= lx1; ++x) {
                            putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, strokePixel);
                        }
                        const int rxStart = std::max({cx0, rightStart, lx1 + 1});
                        for (int x = rxStart; x <= cx1; ++x) {
                            putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, strokePixel);
                        }
                    }
                }
            }
            return rgba;
        }

        if (params.type == ShapeType::Ellipse) {
            const int origX0 = static_cast<int>(std::lround(params.x)) - offX;
            const int origY0 = static_cast<int>(std::lround(params.y)) - offY;
            const int rw = std::max(1, static_cast<int>(std::lround(params.width)));
            const int rh = std::max(1, static_cast<int>(std::lround(params.height)));
            const int origX1 = origX0 + rw - 1;
            const int origY1 = origY0 + rh - 1;

            std::vector<uint8_t> strokeMask(static_cast<size_t>(surfaceWidth) * static_cast<size_t>(surfaceHeight), 0);
            std::vector<int> minXRow(static_cast<size_t>(rh), rw);
            std::vector<int> maxXRow(static_cast<size_t>(rh), -1);

            auto markFillRow = [&](int wx, int wy) {
                const int lx = wx - origX0;
                const int ly = wy - origY0;
                if (lx >= 0 && lx < rw && ly >= 0 && ly < rh) {
                    minXRow[static_cast<size_t>(ly)] = std::min(minXRow[static_cast<size_t>(ly)], lx);
                    maxXRow[static_cast<size_t>(ly)] = std::max(maxXRow[static_cast<size_t>(ly)], lx);
                }
            };

            auto markSymmetricQuad = [&](int xLeft, int xRight, int yTop, int yBot) {
                markFillRow(xLeft, yTop);
                markFillRow(xRight, yTop);
                markFillRow(xLeft, yBot);
                markFillRow(xRight, yBot);
                if (canStroke) {
                    stampStrokeMask(strokeMask, xLeft, yTop, false, false);
                    stampStrokeMask(strokeMask, xRight, yTop, true, false);
                    stampStrokeMask(strokeMask, xLeft, yBot, false, true);
                    stampStrokeMask(strokeMask, xRight, yBot, true, true);
                }
            };

            if (rw == 1 || rh == 1) {
                for (int ly = 0; ly < rh; ++ly) {
                    for (int lx = 0; lx < rw; ++lx) {
                        const int wx = origX0 + lx;
                        const int wy = origY0 + ly;
                        markFillRow(wx, wy);
                        if (canStroke) {
                            stampStrokeMask(strokeMask, wx, wy, false, false);
                        }
                    }
                }
            } else {
                int x0 = origX0;
                int y0 = origY0;
                int x1 = origX1;
                int y1 = origY1;
                int64_t a = x1 - x0;
                const int64_t b = y1 - y0;
                int64_t b1 = b & 1;
                int64_t dx = 4 * (1 - a) * b * b;
                int64_t dy = 4 * (b1 + 1) * a * a;
                int64_t err = dx + dy + b1 * a * a;
                y0 += static_cast<int>((b + 1) / 2);
                y1 = y0 - static_cast<int>(b1);
                a = 8 * a * a;
                b1 = 8 * b * b;

                do {
                    markSymmetricQuad(x0, x1, y1, y0);
                    const int64_t e2 = 2 * err;
                    if (e2 <= dy) {
                        y0++;
                        y1--;
                        dy += a;
                        err += dy;
                    }
                    if (e2 >= dx || 2 * err > dy) {
                        x0++;
                        x1--;
                        dx += b1;
                        err += dx;
                    }
                } while (x0 <= x1);

                while (y0 - y1 <= b) {
                    markSymmetricQuad(x0 - 1, x1 + 1, y1, y0);
                    y0++;
                    y1--;
                }
            }

            if (canFill) {
                for (int ly = 0; ly < rh; ++ly) {
                    if (minXRow[static_cast<size_t>(ly)] <= maxXRow[static_cast<size_t>(ly)]) {
                        for (int lx = minXRow[static_cast<size_t>(ly)]; lx <= maxXRow[static_cast<size_t>(ly)]; ++lx) {
                            putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, origX0 + lx, origY0 + ly, fillPixel);
                        }
                    }
                }
            }
            if (canStroke) {
                for (int y = 0; y < surfaceHeight; ++y) {
                    for (int x = 0; x < surfaceWidth; ++x) {
                        if (strokeMask[static_cast<size_t>(y) * static_cast<size_t>(surfaceWidth) + static_cast<size_t>(x)]) {
                            putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, strokePixel);
                        }
                    }
                }
            }
            return rgba;
        }
    }

    auto rasterizeBinaryPass = [&](bool fillPass, Color passPixel) {
        plutovg_surface_t* surface = plutovg_surface_create(surfaceWidth, surfaceHeight);
        if (!surface) {
            return;
        }
        plutovg_canvas_t* pluto = plutovg_canvas_create(surface);
        if (!pluto) {
            plutovg_surface_destroy(surface);
            return;
        }
        ShapeParams maskParams = params;
        maskParams.pixelPerfect = false;
        if (fillPass) {
            maskParams.hasFill = true;
            maskParams.fillColor = {255, 255, 255, 255};
            maskParams.fillOpacity = 1.0f;
            maskParams.hasStroke = false;
        } else {
            maskParams.hasFill = false;
            maskParams.hasStroke = true;
            maskParams.strokeColor = {255, 255, 255, 255};
            maskParams.strokeOpacity = 1.0f;
        }
        drawShapeOnPluto(pluto, maskParams, offsetX, offsetY);

        std::vector<uint8_t> passRgba(static_cast<size_t>(surfaceWidth) * static_cast<size_t>(surfaceHeight) * 4ULL, 0);
        plutovg_convert_argb_to_rgba(
            passRgba.data(),
            plutovg_surface_get_data(surface),
            surfaceWidth,
            surfaceHeight,
            plutovg_surface_get_stride(surface));

        plutovg_canvas_destroy(pluto);
        plutovg_surface_destroy(surface);

        for (int y = 0; y < surfaceHeight; ++y) {
            for (int x = 0; x < surfaceWidth; ++x) {
                const size_t idx = (static_cast<size_t>(y) * static_cast<size_t>(surfaceWidth) + static_cast<size_t>(x)) * 4ULL;
                if (passRgba[idx + 3] >= 128) {
                    putPixelRgbaOver(rgba, surfaceWidth, surfaceHeight, x, y, passPixel);
                }
            }
        }
    };

    if (canFill) {
        rasterizeBinaryPass(true, fillPixel);
    }
    if (canStroke) {
        rasterizeBinaryPass(false, strokePixel);
    }
    return rgba;
}

} // namespace

std::vector<uint8_t> renderShapeToRgba(int surfaceWidth, int surfaceHeight, const ShapeParams& params) {
    if (surfaceWidth <= 0 || surfaceHeight <= 0) {
        return {};
    }
    if (params.pixelPerfect) {
        return renderPixelPerfectShapeRgba(surfaceWidth, surfaceHeight, params, 0.0f, 0.0f);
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

    if (params.pixelPerfect) {
        const auto rgba = renderPixelPerfectShapeRgba(
            clipped.width, clipped.height, params, static_cast<float>(clipped.x), static_cast<float>(clipped.y));
        pasteBlock(canvas, clipped.x, clipped.y, clipped.width, clipped.height, rgba, true);
        return clipped;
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


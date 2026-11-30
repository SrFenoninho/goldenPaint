#pragma once

#include "canvas.h"
#include "rect.h"
#include <cstdint>
#include <vector>

namespace golden {

struct PointF {
    float x{0.0f};
    float y{0.0f};
};

enum class ShapeType : int {
    Line = 0,
    QuadraticCurve = 1,
    CubicCurve = 2,
    ArrowLine = 3,
    Rectangle = 4,
    RoundedRectangle = 5,
    Ellipse = 6,
    Triangle = 7,
    Pentagon = 8,
    Hexagon = 9,
    Star = 10,
    ArrowRight = 11,
    ArrowLeft = 12,
    ArrowUp = 13,
    ArrowDown = 14,
    Heart = 15,
    SpeechBubble = 16,
    FivePointCurve = 17,
    Capsule = 18,
    Diamond = 19,
    RightTriangle = 20,
    Lightning = 21,
    FourPointStar = 22,
    SixPointStar = 23,
    OvalSpeechBubble = 24,
    CloudSpeechBubble = 25
};

bool isOpenLineOrCurve(ShapeType type);

struct ShapeParams {
    ShapeType type{ShapeType::Rectangle};
    float x{0.0f};
    float y{0.0f};
    float width{100.0f};
    float height{100.0f};

    bool useExplicitPoints{false};
    PointF p0{0.0f, 0.0f};
    PointF p1{100.0f, 100.0f};
    PointF p2{50.0f, 0.0f};
    PointF p3{100.0f, 50.0f};
    PointF p4{100.0f, 50.0f};

    bool hasStroke{true};
    Color strokeColor{0, 0, 0, 255};
    float strokeOpacity{1.0f};
    float strokeWidth{3.0f};

    bool hasFill{false};
    Color fillColor{255, 255, 255, 255};
    float fillOpacity{1.0f};

    float rotationDeg{0.0f};
    bool pixelPerfect{false};
    bool flipHorizontal{false};
    bool flipVertical{false};
};

Rect estimateShapeBounds(const ShapeParams& params);

std::vector<uint8_t> renderShapeToRgba(int surfaceWidth, int surfaceHeight, const ShapeParams& params);

Rect stampShape(Canvas& canvas, const ShapeParams& params);

} // namespace golden


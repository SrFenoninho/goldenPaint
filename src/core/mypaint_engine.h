#pragma once

#include "golden/brush.h"
#include "golden/canvas.h"
#include "golden/rect.h"

#include <memory>
#include <string>

namespace golden {

class MyPaintEngine {
public:
    static MyPaintEngine& instance();

    bool loadPreset(BrushType type, const std::string& mybJson);
    bool loadEraserPreset(const std::string& mybJson);
    void resetRng(BrushType type, uint32_t seed);
    void setTouchMask(std::vector<uint8_t>* mask, int width, int height);

    Rect beginStroke(Canvas& canvas, BrushType type, float x, float y, int size, float opacity, Color color, float pressure = 1.0f);
    Rect strokeTo(Canvas& canvas, BrushType type, float x, float y, double dtime, float pressure = 1.0f);
    Rect endStroke(Canvas& canvas, BrushType type);
    void abortStroke();

    Rect strokeLine(Canvas& canvas, BrushType type, Point from, Point to, int size, float opacity, Color color);
    Rect strokePoint(Canvas& canvas, BrushType type, Point p, int size, float opacity, Color color);

    Rect beginEraseStroke(Canvas& canvas, float x, float y, int size,
                          Color eraseColor = {0, 0, 0, 0}, bool squareTip = false, float pressure = 1.0f);
    Rect eraseStrokeTo(Canvas& canvas, float x, float y, double dtime, float pressure = 1.0f);
    Rect endEraseStroke(Canvas& canvas);

    Rect eraseLine(Canvas& canvas, Point from, Point to, int size,
                   Color eraseColor = {0, 0, 0, 0}, bool squareTip = false);
    Rect erasePoint(Canvas& canvas, Point p, int size,
                    Color eraseColor = {0, 0, 0, 0}, bool squareTip = false);

    Rect drawDabDirect(Canvas& canvas, float x, float y, float radius, Color color,
                       float opaque, float hardness, float alphaEraser,
                       float aspectRatio, float angleDeg, float lockAlpha, float colorize);

private:
    MyPaintEngine();
    ~MyPaintEngine();

    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace golden

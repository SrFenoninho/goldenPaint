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

    Rect strokeLine(Canvas& canvas, BrushType type, Point from, Point to, int size, float opacity, Color color);
    Rect strokePoint(Canvas& canvas, BrushType type, Point p, int size, float opacity, Color color);

    Rect eraseLine(Canvas& canvas, Point from, Point to, int size);
    Rect erasePoint(Canvas& canvas, Point p, int size);

private:
    MyPaintEngine();
    ~MyPaintEngine();

    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

} // namespace golden

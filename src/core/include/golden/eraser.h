#pragma once

#include "canvas.h"
#include "rect.h"

namespace golden {

class Eraser {
public:
    explicit Eraser(int size = 4, Color eraseColor = {0, 0, 0, 0});

    int size() const;
    void setSize(int size);

    Color eraseColor() const;
    void setEraseColor(Color color);

    bool useMyPaint() const { return m_useMyPaint; }
    void setUseMyPaint(bool u) { m_useMyPaint = u; }

    bool pixelSquareTip() const { return m_pixelSquareTip; }
    void setPixelSquareTip(bool sq) { m_pixelSquareTip = sq; }

    Rect paintPoint(Canvas& canvas, Point p) const;
    Rect paintLine(Canvas& canvas, Point from, Point to) const;

    Rect beginStroke(Canvas& canvas, Point p, float pressure = 1.0f) const;
    Rect continueStroke(Canvas& canvas, Point p, double dtime, float pressure = 1.0f) const;
    Rect endStroke(Canvas& canvas) const;

private:
    int m_size;
    Color m_eraseColor;
    mutable Point m_lastStrokePoint{0, 0};
    bool m_useMyPaint{true};
    bool m_pixelSquareTip{true};
};

} // namespace golden

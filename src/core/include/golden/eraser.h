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

    Rect paintPoint(Canvas& canvas, Point p) const;
    Rect paintLine(Canvas& canvas, Point from, Point to) const;

private:
    int m_size;
    Color m_eraseColor;
};

} // namespace golden

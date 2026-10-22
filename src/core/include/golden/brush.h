#pragma once

#include "canvas.h"
#include "rect.h"

namespace golden {

class SimpleBrush {
public:
    SimpleBrush(Color color = {0, 0, 0, 255}, int size = 4);

    Color color() const;
    void setColor(Color color);

    int size() const;
    void setSize(int size);

    Rect paintPoint(Canvas& canvas, Point p) const;
    Rect paintLine(Canvas& canvas, Point from, Point to) const;

private:
    Color m_color;
    int m_size;
};

} // namespace golden

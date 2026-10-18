#pragma once

#include "canvas.h"

namespace golden {

struct Point {
    int x{0};
    int y{0};
};

class SimpleBrush {
public:
    SimpleBrush(Color color = {0, 0, 0, 255}, int size = 4);

    Color color() const;
    void setColor(Color color);

    int size() const;
    void setSize(int size);

    void paintPoint(Canvas& canvas, Point p) const;
    void paintLine(Canvas& canvas, Point from, Point to) const;

private:
    Color m_color;
    int m_size;
};

} // namespace golden

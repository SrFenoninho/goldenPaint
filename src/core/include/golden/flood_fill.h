#pragma once

#include "canvas.h"
#include "rect.h"

namespace golden {

Rect floodFill(Canvas& canvas, Point start, Color fillColor, int tolerance = 0, bool contiguous = true);

} // namespace golden

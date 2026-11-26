#pragma once

#include "canvas.h"
#include "rect.h"
#include <cstdint>
#include <vector>

namespace golden {

Rect floodFill(Canvas& canvas, Point start, Color fillColor, int tolerance = 0, bool contiguous = true,
               const Rect* clipBounds = nullptr, const std::vector<uint8_t>* clipMask = nullptr);

} // namespace golden

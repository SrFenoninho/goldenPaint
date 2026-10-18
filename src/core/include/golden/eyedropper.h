#pragma once

#include "canvas.h"

namespace golden {

Color sampleColor(const Canvas& canvas, Point p, Color fallback = {0, 0, 0, 0});

} // namespace golden

#pragma once

#include "canvas.h"

namespace golden {

class LayerStack;

Color sampleColor(const Canvas& canvas, Point p, Color fallback = {0, 0, 0, 0});
Color sampleColor(const LayerStack& stack, Point p, Color fallback = {0, 0, 0, 0});

} // namespace golden

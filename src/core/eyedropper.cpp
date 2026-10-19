#include "golden/eyedropper.h"
#include "golden/layer_stack.h"

namespace golden {

Color sampleColor(const Canvas& canvas, Point p, Color fallback) {
    if (p.x < 0 || p.x >= canvas.width() || p.y < 0 || p.y >= canvas.height()) {
        return fallback;
    }
    return canvas.pixel(p.x, p.y);
}

Color sampleColor(const LayerStack& stack, Point p, Color fallback) {
    if (p.x < 0 || p.x >= stack.width() || p.y < 0 || p.y >= stack.height()) {
        return fallback;
    }
    return stack.compositePixel(p.x, p.y);
}

} // namespace golden

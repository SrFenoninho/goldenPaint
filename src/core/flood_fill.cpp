#include "golden/flood_fill.h"

#include <vector>

namespace golden {

namespace {
struct FillRange {
    int left{0};
    int right{0};
    int y{0};
};
}

void floodFill(Canvas& canvas, Point start, Color fillColor) {
    const int width = canvas.width();
    const int height = canvas.height();

    if (start.x < 0 || start.x >= width || start.y < 0 || start.y >= height) {
        return;
    }

    const Color targetColor = canvas.pixel(start.x, start.y);
    if (targetColor == fillColor) {
        return;
    }

    std::vector<uint8_t>& raw = canvas.rawData();

    auto matchesTarget = [&](int x, int y) -> bool {
        const size_t offset = static_cast<size_t>((y * width + x) * 4);
        return raw[offset] == targetColor.r &&
               raw[offset + 1] == targetColor.g &&
               raw[offset + 2] == targetColor.b &&
               raw[offset + 3] == targetColor.a;
    };

    auto setPixelDirect = [&](int x, int y) {
        const size_t offset = static_cast<size_t>((y * width + x) * 4);
        raw[offset] = fillColor.r;
        raw[offset + 1] = fillColor.g;
        raw[offset + 2] = fillColor.b;
        raw[offset + 3] = fillColor.a;
    };

    int initLeft = start.x;
    while (initLeft > 0 && matchesTarget(initLeft - 1, start.y)) {
        --initLeft;
    }

    int initRight = start.x;
    while (initRight + 1 < width && matchesTarget(initRight + 1, start.y)) {
        ++initRight;
    }

    for (int x = initLeft; x <= initRight; ++x) {
        setPixelDirect(x, start.y);
    }

    std::vector<FillRange> stack;
    stack.reserve(256);
    stack.push_back(FillRange{initLeft, initRight, start.y});

    while (!stack.empty()) {
        const FillRange range = stack.back();
        stack.pop_back();

        const int nextY[2] = {range.y - 1, range.y + 1};
        for (int ny : nextY) {
            if (ny < 0 || ny >= height) {
                continue;
            }

            for (int x = range.left; x <= range.right; ++x) {
                if (matchesTarget(x, ny)) {
                    int lx = x;
                    while (lx > 0 && matchesTarget(lx - 1, ny)) {
                        --lx;
                    }
                    int rx = x;
                    while (rx + 1 < width && matchesTarget(rx + 1, ny)) {
                        ++rx;
                    }
                    for (int fillX = lx; fillX <= rx; ++fillX) {
                        setPixelDirect(fillX, ny);
                    }
                    stack.push_back(FillRange{lx, rx, ny});
                    x = rx + 1;
                }
            }
        }
    }
}

} // namespace golden

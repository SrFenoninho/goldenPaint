#include "golden/flood_fill.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <vector>

namespace golden {

namespace {
struct FillRange {
    int left{0};
    int right{0};
    int y{0};
};
}

Rect floodFill(Canvas& canvas, Point start, Color fillColor, int tolerance, bool contiguous) {
    const int width = canvas.width();
    const int height = canvas.height();

    if (start.x < 0 || start.x >= width || start.y < 0 || start.y >= height) {
        return {0, 0, 0, 0};
    }

    const int tol = std::clamp(tolerance, 0, 255);
    const Color targetColor = canvas.pixel(start.x, start.y);
    if (tol == 0 && contiguous && targetColor == fillColor) {
        return {0, 0, 0, 0};
    }

    std::vector<uint8_t>& raw = canvas.rawData();
    int minX = INT_MAX;
    int minY = INT_MAX;
    int maxX = -1;
    int maxY = -1;

    auto matchesTarget = [&](int x, int y) -> bool {
        const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4ULL;
        const int dr = std::abs(static_cast<int>(raw[offset]) - static_cast<int>(targetColor.r));
        const int dg = std::abs(static_cast<int>(raw[offset + 1]) - static_cast<int>(targetColor.g));
        const int db = std::abs(static_cast<int>(raw[offset + 2]) - static_cast<int>(targetColor.b));
        const int da = std::abs(static_cast<int>(raw[offset + 3]) - static_cast<int>(targetColor.a));
        return std::max({dr, dg, db, da}) <= tol;
    };

    auto setPixelDirect = [&](int x, int y) {
        const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4ULL;
        if (raw[offset] == fillColor.r &&
            raw[offset + 1] == fillColor.g &&
            raw[offset + 2] == fillColor.b &&
            raw[offset + 3] == fillColor.a) {
            return;
        }
        raw[offset] = fillColor.r;
        raw[offset + 1] = fillColor.g;
        raw[offset + 2] = fillColor.b;
        raw[offset + 3] = fillColor.a;

        minX = std::min(minX, x);
        minY = std::min(minY, y);
        maxX = std::max(maxX, x);
        maxY = std::max(maxY, y);
    };

    if (!contiguous) {
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                if (matchesTarget(x, y)) {
                    setPixelDirect(x, y);
                }
            }
        }
        if (maxX < 0) {
            return {0, 0, 0, 0};
        }
        return {minX, minY, maxX - minX + 1, maxY - minY + 1};
    }

    std::vector<uint8_t> visited(static_cast<size_t>(width) * static_cast<size_t>(height), 0);
    auto canVisit = [&](int x, int y) -> bool {
        const size_t vIdx = static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x);
        return !visited[vIdx] && matchesTarget(x, y);
    };

    int initLeft = start.x;
    while (initLeft > 0 && canVisit(initLeft - 1, start.y)) {
        --initLeft;
    }

    int initRight = start.x;
    while (initRight + 1 < width && canVisit(initRight + 1, start.y)) {
        ++initRight;
    }

    for (int x = initLeft; x <= initRight; ++x) {
        visited[static_cast<size_t>(start.y) * static_cast<size_t>(width) + static_cast<size_t>(x)] = 1;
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
                if (canVisit(x, ny)) {
                    int lx = x;
                    while (lx > 0 && canVisit(lx - 1, ny)) {
                        --lx;
                    }
                    int rx = x;
                    while (rx + 1 < width && canVisit(rx + 1, ny)) {
                        ++rx;
                    }
                    for (int fillX = lx; fillX <= rx; ++fillX) {
                        visited[static_cast<size_t>(ny) * static_cast<size_t>(width) + static_cast<size_t>(fillX)] = 1;
                        setPixelDirect(fillX, ny);
                    }
                    stack.push_back(FillRange{lx, rx, ny});
                    x = rx + 1;
                }
            }
        }
    }

    if (maxX < 0) {
        return {0, 0, 0, 0};
    }
    return {minX, minY, maxX - minX + 1, maxY - minY + 1};
}

} // namespace golden

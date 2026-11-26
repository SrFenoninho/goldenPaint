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

Rect floodFill(Canvas& canvas, Point start, Color fillColor, int tolerance, bool contiguous,
               const Rect* clipBounds, const std::vector<uint8_t>* clipMask) {
    const int width = canvas.width();
    const int height = canvas.height();

    if (start.x < 0 || start.x >= width || start.y < 0 || start.y >= height) {
        return {0, 0, 0, 0};
    }

    if (fillColor.a == 0) {
        return {0, 0, 0, 0};
    }

    const bool hasClip = (clipBounds != nullptr && clipBounds->width > 0 && clipBounds->height > 0);
    const bool hasClipMask = hasClip && clipMask != nullptr &&
                             clipMask->size() >= static_cast<size_t>(clipBounds->width) *
                                                 static_cast<size_t>(clipBounds->height);
    auto inClip = [&](int x, int y) -> bool {
        if (!hasClip) {
            return true;
        }
        if (x < clipBounds->x || x >= clipBounds->x + clipBounds->width ||
            y < clipBounds->y || y >= clipBounds->y + clipBounds->height) {
            return false;
        }
        if (!hasClipMask) {
            return true;
        }
        const size_t mIdx = static_cast<size_t>(y - clipBounds->y) * static_cast<size_t>(clipBounds->width) +
                            static_cast<size_t>(x - clipBounds->x);
        return (*clipMask)[mIdx] > 0;
    };

    if (!inClip(start.x, start.y)) {
        return {0, 0, 0, 0};
    }

    const int tol = std::clamp(tolerance, 0, 255);
    const Color targetColor = canvas.pixel(start.x, start.y);
    if (tol == 0 && fillColor.a == 255 && targetColor == fillColor) {
        return {0, 0, 0, 0};
    }

    std::vector<uint8_t>& raw = canvas.rawData();
    int minX = INT_MAX;
    int minY = INT_MAX;
    int maxX = -1;
    int maxY = -1;

    auto matchesTarget = [&](int x, int y) -> bool {
        if (!inClip(x, y)) {
            return false;
        }
        const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4ULL;
        const uint8_t pa = raw[offset + 3];
        if (targetColor.a == 0 && pa == 0) {
            return true;
        }
        const int dr = std::abs(static_cast<int>(raw[offset]) - static_cast<int>(targetColor.r));
        const int dg = std::abs(static_cast<int>(raw[offset + 1]) - static_cast<int>(targetColor.g));
        const int db = std::abs(static_cast<int>(raw[offset + 2]) - static_cast<int>(targetColor.b));
        const int da = std::abs(static_cast<int>(pa) - static_cast<int>(targetColor.a));
        return std::max({dr, dg, db, da}) <= tol;
    };

    auto setPixelDirect = [&](int x, int y) {
        const size_t offset = (static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)) * 4ULL;
        uint8_t outR = fillColor.r;
        uint8_t outG = fillColor.g;
        uint8_t outB = fillColor.b;
        uint8_t outA = fillColor.a;

        if (fillColor.a < 255) {
            const uint32_t invA = 255U - static_cast<uint32_t>(fillColor.a);
            const uint32_t dstContribA = (static_cast<uint32_t>(raw[offset + 3]) * invA + 127U) / 255U;
            const uint32_t blendedA = static_cast<uint32_t>(fillColor.a) + dstContribA;
            if (blendedA == 0) {
                outR = outG = outB = outA = 0;
            } else {
                const uint32_t halfA = blendedA / 2U;
                outR = static_cast<uint8_t>(std::min<uint32_t>(
                    255U, (static_cast<uint32_t>(fillColor.r) * fillColor.a + static_cast<uint32_t>(raw[offset]) * dstContribA + halfA) / blendedA));
                outG = static_cast<uint8_t>(std::min<uint32_t>(
                    255U, (static_cast<uint32_t>(fillColor.g) * fillColor.a + static_cast<uint32_t>(raw[offset + 1]) * dstContribA + halfA) / blendedA));
                outB = static_cast<uint8_t>(std::min<uint32_t>(
                    255U, (static_cast<uint32_t>(fillColor.b) * fillColor.a + static_cast<uint32_t>(raw[offset + 2]) * dstContribA + halfA) / blendedA));
                outA = static_cast<uint8_t>(std::min<uint32_t>(255U, blendedA));
            }
        }

        if (raw[offset] == outR &&
            raw[offset + 1] == outG &&
            raw[offset + 2] == outB &&
            raw[offset + 3] == outA) {
            return;
        }
        raw[offset] = outR;
        raw[offset + 1] = outG;
        raw[offset + 2] = outB;
        raw[offset + 3] = outA;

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

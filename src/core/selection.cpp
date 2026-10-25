#include "golden/selection.h"

#include <algorithm>
#include <cstring>

namespace golden {

Rect normalizeRect(int x0, int y0, int x1, int y1) {
    const int left = std::min(x0, x1);
    const int top = std::min(y0, y1);
    const int w = std::abs(x1 - x0) + 1;
    const int h = std::abs(y1 - y0) + 1;
    return Rect{left, top, w, h};
}

Rect intersectWithCanvas(const Rect& rect, int canvasWidth, int canvasHeight) {
    if (canvasWidth <= 0 || canvasHeight <= 0 || rect.width <= 0 || rect.height <= 0) {
        return Rect{0, 0, 0, 0};
    }
    const int x1 = std::max(0, rect.x);
    const int y1 = std::max(0, rect.y);
    const int x2 = std::min(canvasWidth, rect.x + rect.width);
    const int y2 = std::min(canvasHeight, rect.y + rect.height);
    if (x2 <= x1 || y2 <= y1) {
        return Rect{0, 0, 0, 0};
    }
    return Rect{x1, y1, x2 - x1, y2 - y1};
}

std::vector<uint8_t> extractBlock(const Canvas& canvas, const Rect& rect) {
    if (rect.width <= 0 || rect.height <= 0) {
        return {};
    }
    std::vector<uint8_t> block(static_cast<size_t>(rect.width * rect.height * 4), 0);
    const Rect clipped = intersectWithCanvas(rect, canvas.width(), canvas.height());
    if (clipped.width <= 0 || clipped.height <= 0) {
        return block;
    }

    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            const Color c = canvas.pixel(x, y);
            const size_t dstIdx = static_cast<size_t>(((y - rect.y) * rect.width + (x - rect.x)) * 4);
            block[dstIdx] = c.r;
            block[dstIdx + 1] = c.g;
            block[dstIdx + 2] = c.b;
            block[dstIdx + 3] = c.a;
        }
    }
    return block;
}

void clearBlock(Canvas& canvas, const Rect& rect, Color clearColor) {
    const Rect clipped = intersectWithCanvas(rect, canvas.width(), canvas.height());
    if (clipped.width <= 0 || clipped.height <= 0) {
        return;
    }
    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            canvas.setPixel(x, y, clearColor);
        }
    }
}

void pasteBlock(Canvas& canvas, int dstX, int dstY, int blockWidth, int blockHeight,
                const std::vector<uint8_t>& blockPixels, bool blend) {
    if (blockWidth <= 0 || blockHeight <= 0 || blockPixels.size() < static_cast<size_t>(blockWidth * blockHeight * 4)) {
        return;
    }
    const Rect destRect{dstX, dstY, blockWidth, blockHeight};
    const Rect clipped = intersectWithCanvas(destRect, canvas.width(), canvas.height());
    if (clipped.width <= 0 || clipped.height <= 0) {
        return;
    }

    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            const int srcX = x - dstX;
            const int srcY = y - dstY;
            const size_t srcIdx = static_cast<size_t>((srcY * blockWidth + srcX) * 4);
            const Color src{blockPixels[srcIdx], blockPixels[srcIdx + 1], blockPixels[srcIdx + 2], blockPixels[srcIdx + 3]};

            if (blend) {
                if (src.a == 0) continue;
                if (src.a == 255) {
                    canvas.setPixel(x, y, src);
                } else {
                    const Color dst = canvas.pixel(x, y);
                    const uint32_t invA = 255 - src.a;
                    const uint32_t outA = src.a + (dst.a * invA) / 255;
                    if (outA == 0) {
                        canvas.setPixel(x, y, {0, 0, 0, 0});
                    } else {
                        const uint32_t outR = (src.r * src.a + dst.r * dst.a * invA / 255) / outA;
                        const uint32_t outG = (src.g * src.a + dst.g * dst.a * invA / 255) / outA;
                        const uint32_t outB = (src.b * src.a + dst.b * dst.a * invA / 255) / outA;
                        canvas.setPixel(x, y, {static_cast<uint8_t>(outR), static_cast<uint8_t>(outG), static_cast<uint8_t>(outB), static_cast<uint8_t>(outA)});
                    }
                }
            } else {
                canvas.setPixel(x, y, src);
            }
        }
    }
}

void moveBlock(Canvas& canvas, const Rect& srcRect, int dstX, int dstY) {
    if (srcRect.width <= 0 || srcRect.height <= 0) {
        return;
    }
    const auto block = extractBlock(canvas, srcRect);
    clearBlock(canvas, srcRect, {0, 0, 0, 0});
    pasteBlock(canvas, dstX, dstY, srcRect.width, srcRect.height, block, false);
}

} // namespace golden

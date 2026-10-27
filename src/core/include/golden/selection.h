#pragma once

#include "canvas.h"
#include "rect.h"
#include <cstdint>
#include <vector>

namespace golden {

Rect normalizeRect(int x0, int y0, int x1, int y1);

Rect intersectWithCanvas(const Rect& rect, int canvasWidth, int canvasHeight);

std::vector<uint8_t> extractBlock(const Canvas& canvas, const Rect& rect);

void clearBlock(Canvas& canvas, const Rect& rect, Color clearColor = {0, 0, 0, 0});

void pasteBlock(Canvas& canvas, int dstX, int dstY, int blockWidth, int blockHeight,
                const std::vector<uint8_t>& blockPixels, bool blend = false);

void moveBlock(Canvas& canvas, const Rect& srcRect, int dstX, int dstY);

} // namespace golden

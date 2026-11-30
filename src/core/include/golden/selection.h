#pragma once

#include "canvas.h"
#include "rect.h"
#include <cstdint>
#include <vector>

namespace golden {

struct FreeformSelection {
    Rect bounds{0, 0, 0, 0};
    std::vector<uint8_t> mask;

    bool isEmpty() const {
        return bounds.isEmpty() || mask.empty();
    }
};

Rect normalizeRect(int x0, int y0, int x1, int y1);

Rect intersectWithCanvas(const Rect& rect, int canvasWidth, int canvasHeight);

std::vector<uint8_t> extractBlock(const Canvas& canvas, const Rect& rect);

void clearBlock(Canvas& canvas, const Rect& rect, Color clearColor = {0, 0, 0, 0});

void pasteBlock(Canvas& canvas, int dstX, int dstY, int blockWidth, int blockHeight,
                const std::vector<uint8_t>& blockPixels, bool blend = false);

void moveBlock(Canvas& canvas, const Rect& srcRect, int dstX, int dstY);

FreeformSelection rasterizeLassoMask(const std::vector<Point>& polygon, int canvasWidth, int canvasHeight);

std::vector<uint8_t> extractMaskedBlock(const Canvas& canvas, const Rect& rect, const std::vector<uint8_t>& mask);

void clearMaskedBlock(Canvas& canvas, const Rect& rect, const std::vector<uint8_t>& mask,
                      Color clearColor = {0, 0, 0, 0});

void moveMaskedBlock(Canvas& canvas, const Rect& srcRect, const std::vector<uint8_t>& mask, int dstX, int dstY);

void applySelectionClip(Canvas& canvas,
                        const std::vector<uint8_t>& beforePixels,
                        const Rect& selectionBounds,
                        const std::vector<uint8_t>& selectionMask,
                        const Rect& dirtyRegion = {0, 0, 0, 0});

std::vector<uint8_t> rotateBlock90(const std::vector<uint8_t>& src, int srcWidth, int srcHeight, bool clockwise);

} // namespace golden

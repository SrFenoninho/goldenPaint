#include "golden/selection.h"
#include "plutovg.h"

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
    std::vector<uint8_t> block(static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height) * 4ULL, 0);
    const Rect clipped = intersectWithCanvas(rect, canvas.width(), canvas.height());
    if (clipped.width <= 0 || clipped.height <= 0) {
        return block;
    }

    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            const Color c = canvas.pixel(x, y);
            const size_t dstIdx = (static_cast<size_t>(y - rect.y) * static_cast<size_t>(rect.width) +
                                   static_cast<size_t>(x - rect.x)) * 4ULL;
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
    if (blockWidth <= 0 || blockHeight <= 0 ||
        blockPixels.size() < static_cast<size_t>(blockWidth) * static_cast<size_t>(blockHeight) * 4ULL) {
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
            const size_t srcIdx = (static_cast<size_t>(srcY) * static_cast<size_t>(blockWidth) +
                                   static_cast<size_t>(srcX)) * 4ULL;
            const Color src{blockPixels[srcIdx], blockPixels[srcIdx + 1], blockPixels[srcIdx + 2], blockPixels[srcIdx + 3]};

            if (blend) {
                if (src.a == 0) continue;
                if (src.a == 255) {
                    canvas.setPixel(x, y, src);
                } else {
                    const Color dst = canvas.pixel(x, y);
                    const uint32_t invA = 255U - static_cast<uint32_t>(src.a);
                    const uint32_t dstContribA = (static_cast<uint32_t>(dst.a) * invA + 127U) / 255U;
                    const uint32_t outA = static_cast<uint32_t>(src.a) + dstContribA;
                    if (outA == 0) {
                        canvas.setPixel(x, y, {0, 0, 0, 0});
                    } else {
                        const uint32_t halfA = outA / 2U;
                        const uint32_t outR = std::min<uint32_t>(
                            255U, (static_cast<uint32_t>(src.r) * src.a + static_cast<uint32_t>(dst.r) * dstContribA + halfA) / outA);
                        const uint32_t outG = std::min<uint32_t>(
                            255U, (static_cast<uint32_t>(src.g) * src.a + static_cast<uint32_t>(dst.g) * dstContribA + halfA) / outA);
                        const uint32_t outB = std::min<uint32_t>(
                            255U, (static_cast<uint32_t>(src.b) * src.a + static_cast<uint32_t>(dst.b) * dstContribA + halfA) / outA);
                        canvas.setPixel(x, y, {
                            static_cast<uint8_t>(outR),
                            static_cast<uint8_t>(outG),
                            static_cast<uint8_t>(outB),
                            static_cast<uint8_t>(std::min<uint32_t>(255U, outA))
                        });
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

FreeformSelection rasterizeLassoMask(const std::vector<Point>& polygon, int canvasWidth, int canvasHeight) {
    if (polygon.size() < 3 || canvasWidth <= 0 || canvasHeight <= 0) {
        return {};
    }

    int minX = polygon[0].x;
    int maxX = polygon[0].x;
    int minY = polygon[0].y;
    int maxY = polygon[0].y;
    for (const auto& pt : polygon) {
        minX = std::min(minX, pt.x);
        maxX = std::max(maxX, pt.x);
        minY = std::min(minY, pt.y);
        maxY = std::max(maxY, pt.y);
    }

    const Rect rawBounds{minX, minY, (maxX - minX) + 1, (maxY - minY) + 1};
    const Rect bounds = intersectWithCanvas(rawBounds, canvasWidth, canvasHeight);
    if (bounds.isEmpty()) {
        return {};
    }

    plutovg_surface_t* surface = plutovg_surface_create(bounds.width, bounds.height);
    if (!surface) {
        return {};
    }
    plutovg_canvas_t* pluto = plutovg_canvas_create(surface);
    if (!pluto) {
        plutovg_surface_destroy(surface);
        return {};
    }

    plutovg_canvas_translate(pluto, -static_cast<float>(bounds.x), -static_cast<float>(bounds.y));
    plutovg_canvas_new_path(pluto);
    for (size_t i = 0; i < polygon.size(); ++i) {
        const float px = static_cast<float>(polygon[i].x) + 0.5f;
        const float py = static_cast<float>(polygon[i].y) + 0.5f;
        if (i == 0) {
            plutovg_canvas_move_to(pluto, px, py);
        } else {
            plutovg_canvas_line_to(pluto, px, py);
        }
    }
    plutovg_canvas_close_path(pluto);
    plutovg_canvas_set_fill_rule(pluto, PLUTOVG_FILL_RULE_EVEN_ODD);
    plutovg_canvas_set_rgba(pluto, 1.0f, 1.0f, 1.0f, 1.0f);
    plutovg_canvas_fill(pluto);

    std::vector<uint8_t> rgba(static_cast<size_t>(bounds.width) * static_cast<size_t>(bounds.height) * 4, 0);
    plutovg_convert_argb_to_rgba(
        rgba.data(),
        plutovg_surface_get_data(surface),
        bounds.width,
        bounds.height,
        plutovg_surface_get_stride(surface));

    plutovg_canvas_destroy(pluto);
    plutovg_surface_destroy(surface);

    FreeformSelection result;
    result.bounds = bounds;
    result.mask.resize(static_cast<size_t>(bounds.width) * static_cast<size_t>(bounds.height), 0);
    bool anyNonZero = false;
    for (size_t i = 0; i < result.mask.size(); ++i) {
        const uint8_t a = (rgba[i * 4 + 3] >= 128) ? 255 : 0;
        result.mask[i] = a;
        if (a > 0) {
            anyNonZero = true;
        }
    }

    if (!anyNonZero) {
        return {};
    }
    return result;
}

std::vector<uint8_t> extractMaskedBlock(const Canvas& canvas, const Rect& rect, const std::vector<uint8_t>& mask) {
    if (rect.width <= 0 || rect.height <= 0) {
        return {};
    }
    const size_t totalPixels = static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height);
    if (mask.size() < totalPixels) {
        return extractBlock(canvas, rect);
    }

    std::vector<uint8_t> block(totalPixels * 4, 0);
    const Rect clipped = intersectWithCanvas(rect, canvas.width(), canvas.height());
    if (clipped.isEmpty()) {
        return block;
    }

    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            const size_t localIdx = static_cast<size_t>(y - rect.y) * static_cast<size_t>(rect.width) +
                                    static_cast<size_t>(x - rect.x);
            const uint8_t m = mask[localIdx];
            if (m == 0) {
                continue;
            }
            const Color c = canvas.pixel(x, y);
            const uint8_t outA = static_cast<uint8_t>((static_cast<uint32_t>(c.a) * m + 127) / 255);
            if (outA == 0) {
                continue;
            }
            const size_t dstIdx = localIdx * 4ULL;
            block[dstIdx] = c.r;
            block[dstIdx + 1] = c.g;
            block[dstIdx + 2] = c.b;
            block[dstIdx + 3] = outA;
        }
    }
    return block;
}

void clearMaskedBlock(Canvas& canvas, const Rect& rect, const std::vector<uint8_t>& mask, Color clearColor) {
    if (rect.width <= 0 || rect.height <= 0) {
        return;
    }
    const size_t totalPixels = static_cast<size_t>(rect.width) * static_cast<size_t>(rect.height);
    if (mask.size() < totalPixels) {
        clearBlock(canvas, rect, clearColor);
        return;
    }

    const Rect clipped = intersectWithCanvas(rect, canvas.width(), canvas.height());
    if (clipped.isEmpty()) {
        return;
    }

    for (int y = clipped.y; y < clipped.y + clipped.height; ++y) {
        for (int x = clipped.x; x < clipped.x + clipped.width; ++x) {
            const size_t localIdx = static_cast<size_t>(y - rect.y) * static_cast<size_t>(rect.width) +
                                    static_cast<size_t>(x - rect.x);
            const uint8_t m = mask[localIdx];
            if (m == 0) {
                continue;
            }
            if (m == 255) {
                canvas.setPixel(x, y, clearColor);
            } else {
                const Color c = canvas.pixel(x, y);
                if (clearColor.a == 0) {
                    const uint8_t remA = static_cast<uint8_t>((static_cast<uint32_t>(c.a) * (255 - m) + 127) / 255);
                    if (remA == 0) {
                        canvas.setPixel(x, y, {0, 0, 0, 0});
                    } else {
                        canvas.setPixel(x, y, {c.r, c.g, c.b, remA});
                    }
                } else {
                    const uint32_t invM = 255U - static_cast<uint32_t>(m);
                    const uint8_t outR = static_cast<uint8_t>((static_cast<uint32_t>(clearColor.r) * m + static_cast<uint32_t>(c.r) * invM + 127U) / 255U);
                    const uint8_t outG = static_cast<uint8_t>((static_cast<uint32_t>(clearColor.g) * m + static_cast<uint32_t>(c.g) * invM + 127U) / 255U);
                    const uint8_t outB = static_cast<uint8_t>((static_cast<uint32_t>(clearColor.b) * m + static_cast<uint32_t>(c.b) * invM + 127U) / 255U);
                    const uint8_t outA = static_cast<uint8_t>((static_cast<uint32_t>(clearColor.a) * m + static_cast<uint32_t>(c.a) * invM + 127U) / 255U);
                    canvas.setPixel(x, y, {outR, outG, outB, outA});
                }
            }
        }
    }
}

void moveMaskedBlock(Canvas& canvas, const Rect& srcRect, const std::vector<uint8_t>& mask, int dstX, int dstY) {
    if (srcRect.width <= 0 || srcRect.height <= 0) {
        return;
    }
    if (mask.size() < static_cast<size_t>(srcRect.width) * static_cast<size_t>(srcRect.height)) {
        moveBlock(canvas, srcRect, dstX, dstY);
        return;
    }
    const auto block = extractMaskedBlock(canvas, srcRect, mask);
    clearMaskedBlock(canvas, srcRect, mask);
    pasteBlock(canvas, dstX, dstY, srcRect.width, srcRect.height, block, true);
}

void applySelectionClip(Canvas& canvas,
                        const std::vector<uint8_t>& beforePixels,
                        const Rect& selectionBounds,
                        const std::vector<uint8_t>& selectionMask,
                        const Rect& dirtyRegion) {
    const int cw = canvas.width();
    const int ch = canvas.height();
    if (cw <= 0 || ch <= 0) {
        return;
    }
    const size_t totalBytes = static_cast<size_t>(cw) * static_cast<size_t>(ch) * 4ULL;
    auto& raw = canvas.rawData();
    if (beforePixels.size() < totalBytes || raw.size() < totalBytes) {
        return;
    }

    const Rect area = dirtyRegion.isEmpty()
        ? Rect{0, 0, cw, ch}
        : intersectWithCanvas(dirtyRegion, cw, ch);
    if (area.isEmpty()) {
        return;
    }

    const bool hasMask = !selectionMask.empty() &&
                         selectionBounds.width > 0 && selectionBounds.height > 0 &&
                         selectionMask.size() >= static_cast<size_t>(selectionBounds.width) *
                                                 static_cast<size_t>(selectionBounds.height);

    for (int y = area.y; y < area.y + area.height; ++y) {
        const size_t rowBase = static_cast<size_t>(y) * static_cast<size_t>(cw);
        const bool inY = (y >= selectionBounds.y && y < selectionBounds.y + selectionBounds.height);
        for (int x = area.x; x < area.x + area.width; ++x) {
            uint8_t m = 0;
            if (inY && x >= selectionBounds.x && x < selectionBounds.x + selectionBounds.width) {
                if (hasMask) {
                    const size_t mIdx = static_cast<size_t>(y - selectionBounds.y) *
                                        static_cast<size_t>(selectionBounds.width) +
                                        static_cast<size_t>(x - selectionBounds.x);
                    m = selectionMask[mIdx];
                } else {
                    m = 255;
                }
            }

            if (m == 255) {
                continue;
            }
            const size_t off = (rowBase + static_cast<size_t>(x)) * 4ULL;
            if (m == 0) {
                raw[off + 0] = beforePixels[off + 0];
                raw[off + 1] = beforePixels[off + 1];
                raw[off + 2] = beforePixels[off + 2];
                raw[off + 3] = beforePixels[off + 3];
            } else {
                const uint32_t wNew = static_cast<uint32_t>(m);
                const uint32_t wOld = 255U - wNew;
                const uint32_t aNewW = static_cast<uint32_t>(raw[off + 3]) * wNew;
                const uint32_t aOldW = static_cast<uint32_t>(beforePixels[off + 3]) * wOld;
                const uint32_t sumAW = aNewW + aOldW;
                const uint32_t outA = (sumAW + 127U) / 255U;
                if (sumAW == 0U || outA == 0U) {
                    raw[off + 0] = 0;
                    raw[off + 1] = 0;
                    raw[off + 2] = 0;
                    raw[off + 3] = 0;
                } else {
                    const uint32_t halfSum = sumAW / 2U;
                    for (int c = 0; c < 3; ++c) {
                        raw[off + c] = static_cast<uint8_t>(std::min<uint32_t>(
                            255U,
                            (static_cast<uint32_t>(raw[off + c]) * aNewW +
                             static_cast<uint32_t>(beforePixels[off + c]) * aOldW + halfSum) / sumAW));
                    }
                    raw[off + 3] = static_cast<uint8_t>(std::min<uint32_t>(255U, outA));
                }
            }
        }
    }
}

std::vector<uint8_t> rotateBlock90(const std::vector<uint8_t>& src, int srcWidth, int srcHeight, bool clockwise) {
    if (srcWidth <= 0 || srcHeight <= 0 ||
        src.size() < static_cast<size_t>(srcWidth) * static_cast<size_t>(srcHeight) * 4ULL) {
        return {};
    }
    const int dstW = srcHeight;
    const int dstH = srcWidth;
    std::vector<uint8_t> dst(static_cast<size_t>(dstW) * static_cast<size_t>(dstH) * 4ULL, 0);
    for (int y = 0; y < srcHeight; ++y) {
        for (int x = 0; x < srcWidth; ++x) {
            const int nx = clockwise ? (srcHeight - 1 - y) : y;
            const int ny = clockwise ? x : (srcWidth - 1 - x);
            const size_t srcOff = (static_cast<size_t>(y) * static_cast<size_t>(srcWidth) + static_cast<size_t>(x)) * 4ULL;
            const size_t dstOff = (static_cast<size_t>(ny) * static_cast<size_t>(dstW) + static_cast<size_t>(nx)) * 4ULL;
            dst[dstOff + 0] = src[srcOff + 0];
            dst[dstOff + 1] = src[srcOff + 1];
            dst[dstOff + 2] = src[srcOff + 2];
            dst[dstOff + 3] = src[srcOff + 3];
        }
    }
    return dst;
}

} // namespace golden

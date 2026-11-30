#include "golden/stickers.h"

#include <algorithm>
#include <cmath>

namespace golden {

namespace {

constexpr double kPi = 3.14159265358979323846;

uint8_t clampByte(double v) {
    return static_cast<uint8_t>(std::clamp(std::lround(v), 0L, 255L));
}

} // namespace

Rect stampTransformedBuffer(Canvas& dst,
                            const uint8_t* srcRgba,
                            int srcWidth,
                            int srcHeight,
                            const StickerTransform& transform) {
    if (!srcRgba || srcWidth <= 0 || srcHeight <= 0 ||
        transform.dstWidth <= 0.0f || transform.dstHeight <= 0.0f ||
        dst.width() <= 0 || dst.height() <= 0) {
        return {0, 0, 0, 0};
    }

    const double clampedOpacity = std::clamp(static_cast<double>(transform.opacity), 0.0, 1.0);
    if (clampedOpacity <= 0.0) {
        return {0, 0, 0, 0};
    }

    const double dstW = static_cast<double>(transform.dstWidth);
    const double dstH = static_cast<double>(transform.dstHeight);
    const double halfW = dstW * 0.5;
    const double halfH = dstH * 0.5;
    const double cx = static_cast<double>(transform.dstX) + halfW;
    const double cy = static_cast<double>(transform.dstY) + halfH;

    const double theta = static_cast<double>(transform.rotationDeg) * (kPi / 180.0);
    const double cosT = std::cos(theta);
    const double sinT = std::sin(theta);

    const double extX = std::abs(halfW * cosT) + std::abs(halfH * sinT);
    const double extY = std::abs(halfW * sinT) + std::abs(halfH * cosT);

    const int minX = std::max(0, static_cast<int>(std::floor(cx - extX - 1.0)));
    const int minY = std::max(0, static_cast<int>(std::floor(cy - extY - 1.0)));
    const int maxX = std::min(dst.width(), static_cast<int>(std::ceil(cx + extX + 1.0)));
    const int maxY = std::min(dst.height(), static_cast<int>(std::ceil(cy + extY + 1.0)));

    if (minX >= maxX || minY >= maxY) {
        return {0, 0, 0, 0};
    }

    int touchedMinX = maxX;
    int touchedMinY = maxY;
    int touchedMaxX = minX;
    int touchedMaxY = minY;
    auto& dstRaw = dst.rawData();
    const int canvasW = dst.width();

    for (int py = minY; py < maxY; ++py) {
        const double dy = (static_cast<double>(py) + 0.5) - cy;
        for (int px = minX; px < maxX; ++px) {
            const double dx = (static_cast<double>(px) + 0.5) - cx;
            const double lx = dx * cosT + dy * sinT;
            const double ly = -dx * sinT + dy * cosT;

            const double edgeX = std::clamp(halfW - std::abs(lx) + 0.5, 0.0, 1.0);
            const double edgeY = std::clamp(halfH - std::abs(ly) + 0.5, 0.0, 1.0);
            const double edgeCoverage = edgeX * edgeY;
            if (edgeCoverage <= 0.0) {
                continue;
            }

            double u = std::clamp((lx + halfW) / dstW, 0.0, 1.0);
            double v = std::clamp((ly + halfH) / dstH, 0.0, 1.0);
            if (transform.flipHorizontal) {
                u = 1.0 - u;
            }
            if (transform.flipVertical) {
                v = 1.0 - v;
            }

            const double sx = std::clamp(u * static_cast<double>(srcWidth) - 0.5, 0.0, static_cast<double>(srcWidth - 1));
            const double sy = std::clamp(v * static_cast<double>(srcHeight) - 0.5, 0.0, static_cast<double>(srcHeight - 1));

            const int x0 = static_cast<int>(std::floor(sx));
            const int x1 = std::min(x0 + 1, srcWidth - 1);
            const int y0 = static_cast<int>(std::floor(sy));
            const int y1 = static_cast<int>(std::floor(sy)) < srcHeight - 1 ? y0 + 1 : y0;

            const double tx = sx - static_cast<double>(x0);
            const double ty = sy - static_cast<double>(y0);

            const double w00 = (1.0 - tx) * (1.0 - ty);
            const double w10 = tx * (1.0 - ty);
            const double w01 = (1.0 - tx) * ty;
            const double w11 = tx * ty;

            const size_t i00 = (static_cast<size_t>(y0) * static_cast<size_t>(srcWidth) + static_cast<size_t>(x0)) * 4ULL;
            const size_t i10 = (static_cast<size_t>(y0) * static_cast<size_t>(srcWidth) + static_cast<size_t>(x1)) * 4ULL;
            const size_t i01 = (static_cast<size_t>(y1) * static_cast<size_t>(srcWidth) + static_cast<size_t>(x0)) * 4ULL;
            const size_t i11 = (static_cast<size_t>(y1) * static_cast<size_t>(srcWidth) + static_cast<size_t>(x1)) * 4ULL;

            const double a00 = static_cast<double>(srcRgba[i00 + 3]) / 255.0;
            const double a10 = static_cast<double>(srcRgba[i10 + 3]) / 255.0;
            const double a01 = static_cast<double>(srcRgba[i01 + 3]) / 255.0;
            const double a11 = static_cast<double>(srcRgba[i11 + 3]) / 255.0;

            const double interpA = w00 * a00 + w10 * a10 + w01 * a01 + w11 * a11;
            const double aTop = interpA * clampedOpacity * edgeCoverage;

            if (aTop <= 0.0 || interpA <= 0.0) {
                continue;
            }

            touchedMinX = std::min(touchedMinX, px);
            touchedMinY = std::min(touchedMinY, py);
            touchedMaxX = std::max(touchedMaxX, px + 1);
            touchedMaxY = std::max(touchedMaxY, py + 1);

            const double premR = w00 * srcRgba[i00] * a00 + w10 * srcRgba[i10] * a10 +
                                 w01 * srcRgba[i01] * a01 + w11 * srcRgba[i11] * a11;
            const double premG = w00 * srcRgba[i00 + 1] * a00 + w10 * srcRgba[i10 + 1] * a10 +
                                 w01 * srcRgba[i01 + 1] * a01 + w11 * srcRgba[i11 + 1] * a11;
            const double premB = w00 * srcRgba[i00 + 2] * a00 + w10 * srcRgba[i10 + 2] * a10 +
                                 w01 * srcRgba[i01 + 2] * a01 + w11 * srcRgba[i11 + 2] * a11;

            const double srcR = premR / interpA;
            const double srcG = premG / interpA;
            const double srcB = premB / interpA;

            const size_t dstIdx = (static_cast<size_t>(py) * static_cast<size_t>(canvasW) + static_cast<size_t>(px)) * 4ULL;
            const double aBot = static_cast<double>(dstRaw[dstIdx + 3]) / 255.0;
            const double aOut = aTop + aBot * (1.0 - aTop);

            if (aOut <= 0.0) {
                dstRaw[dstIdx] = 0;
                dstRaw[dstIdx + 1] = 0;
                dstRaw[dstIdx + 2] = 0;
                dstRaw[dstIdx + 3] = 0;
                continue;
            }

            const double outR = (aTop * srcR + (1.0 - aTop) * aBot * static_cast<double>(dstRaw[dstIdx])) / aOut;
            const double outG = (aTop * srcG + (1.0 - aTop) * aBot * static_cast<double>(dstRaw[dstIdx + 1])) / aOut;
            const double outB = (aTop * srcB + (1.0 - aTop) * aBot * static_cast<double>(dstRaw[dstIdx + 2])) / aOut;

            dstRaw[dstIdx] = clampByte(outR);
            dstRaw[dstIdx + 1] = clampByte(outG);
            dstRaw[dstIdx + 2] = clampByte(outB);
            dstRaw[dstIdx + 3] = clampByte(aOut * 255.0);
        }
    }

    if (touchedMinX >= touchedMaxX || touchedMinY >= touchedMaxY) {
        return {0, 0, 0, 0};
    }
    return {touchedMinX, touchedMinY, touchedMaxX - touchedMinX, touchedMaxY - touchedMinY};
}

Rect stampTransformedBuffer(Canvas& dst,
                            const uint8_t* srcRgba,
                            int srcWidth,
                            int srcHeight,
                            float dstX,
                            float dstY,
                            float dstWidth,
                            float dstHeight,
                            float rotationDeg,
                            bool flipHorizontal,
                            bool flipVertical,
                            float opacity) {
    StickerTransform t;
    t.dstX = dstX;
    t.dstY = dstY;
    t.dstWidth = dstWidth;
    t.dstHeight = dstHeight;
    t.rotationDeg = rotationDeg;
    t.flipHorizontal = flipHorizontal;
    t.flipVertical = flipVertical;
    t.opacity = opacity;
    return stampTransformedBuffer(dst, srcRgba, srcWidth, srcHeight, t);
}

} // namespace golden

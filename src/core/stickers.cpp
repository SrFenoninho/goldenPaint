#include "golden/stickers.h"

#include <algorithm>
#include <cmath>

namespace golden {

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 6.28318530717958647692;

uint8_t clampByte(double v) {
    return static_cast<uint8_t>(std::clamp(std::lround(v), 0L, 255L));
}

uint32_t hash2dPeriodic(int x, int y, int periodX, int periodY, uint32_t seed) {
    const int px = ((x % periodX) + periodX) % periodX;
    const int py = ((y % periodY) + periodY) % periodY;
    uint32_t h = seed ^ (static_cast<uint32_t>(px) * 374761393U) ^ (static_cast<uint32_t>(py) * 668265263U);
    h = (h ^ (h >> 13U)) * 1274126177U;
    return h ^ (h >> 16U);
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

Canvas generateProceduralTexture(ProceduralTexture type, int width, int height) {
    const int w = std::max(1, width);
    const int h = std::max(1, height);
    Canvas tex(w, h, {255, 255, 255, 255});

    for (int y = 0; y < h; ++y) {
        const double ny = static_cast<double>(y) / static_cast<double>(h);
        for (int x = 0; x < w; ++x) {
            const double nx = static_cast<double>(x) / static_cast<double>(w);
            Color c{255, 255, 255, 255};

            switch (type) {
            case ProceduralTexture::Wood: {
                const double warp = 0.14 * std::sin(kTwoPi * nx) + 0.05 * std::sin(2.0 * kTwoPi * nx + kTwoPi * ny);
                const double rings = 0.5 + 0.5 * std::sin(kTwoPi * (6.0 * ny + warp));
                const double fine = 0.5 + 0.5 * std::sin(kTwoPi * (24.0 * ny + 2.0 * nx));
                const double v = 0.82 * rings + 0.18 * fine;
                c.r = clampByte(138.0 + 62.0 * v);
                c.g = clampByte(88.0 + 48.0 * v);
                c.b = clampByte(46.0 + 28.0 * v);
                break;
            }
            case ProceduralTexture::Stone: {
                const double low = 0.5 + 0.25 * std::sin(kTwoPi * 3.0 * nx + 0.7) + 0.25 * std::cos(kTwoPi * 3.0 * ny - 0.4);
                const double mid = 0.5 + 0.25 * std::sin(kTwoPi * (7.0 * nx + 5.0 * ny)) + 0.25 * std::cos(kTwoPi * (6.0 * nx - 8.0 * ny));
                const double grain = static_cast<double>(hash2dPeriodic(x, y, w, h, 0x9E3779B9U) & 0xFFU) / 255.0;
                const double v = 0.45 * low + 0.35 * mid + 0.20 * grain;
                const uint8_t base = clampByte(112.0 + 78.0 * v);
                c = {base, clampByte(static_cast<double>(base) + 3.0), clampByte(static_cast<double>(base) + 6.0), 255};
                break;
            }
            case ProceduralTexture::Fabric: {
                const int cellX = std::max(2, w / 8);
                const int cellY = std::max(2, h / 8);
                const double wx = 0.5 + 0.5 * std::cos(kTwoPi * static_cast<double>(x % cellX) / static_cast<double>(cellX));
                const double wy = 0.5 + 0.5 * std::cos(kTwoPi * static_cast<double>(y % cellY) / static_cast<double>(cellY));
                const bool over = (((x / (cellX / 2)) + (y / (cellY / 2))) & 1) == 0;
                const double shade = over ? (0.65 + 0.35 * wx) : (0.55 + 0.35 * wy);
                c.r = clampByte(72.0 + 95.0 * shade);
                c.g = clampByte(96.0 + 105.0 * shade);
                c.b = clampByte(126.0 + 110.0 * shade);
                break;
            }
            case ProceduralTexture::Paper: {
                const double fiberH = 0.5 + 0.5 * std::sin(kTwoPi * (11.0 * ny + 0.2 * std::sin(kTwoPi * 2.0 * nx)));
                const double fiberV = 0.5 + 0.5 * std::cos(kTwoPi * (9.0 * nx + 0.2 * std::cos(kTwoPi * 2.0 * ny)));
                const double speck = static_cast<double>(hash2dPeriodic(x, y, w, h, 0x517CC1B7U) & 0xFFU) / 255.0;
                const double delta = 8.0 * (fiberH - 0.5) + 6.0 * (fiberV - 0.5) + 10.0 * (speck - 0.5);
                c.r = clampByte(244.0 + delta);
                c.g = clampByte(239.0 + delta);
                c.b = clampByte(226.0 + delta);
                break;
            }
            case ProceduralTexture::Grid: {
                const int stepX = std::max(2, w / 4);
                const int stepY = std::max(2, h / 4);
                const bool onLine = ((x % stepX) == 0) || ((y % stepY) == 0);
                if (onLine) {
                    c = {74, 128, 196, 255};
                } else {
                    c = {245, 248, 252, 255};
                }
                break;
            }
            case ProceduralTexture::Dots: {
                const int cells = 4;
                const double fx = std::fmod(nx * cells, 1.0) - 0.5;
                const double fy = std::fmod(ny * cells, 1.0) - 0.5;
                const double dist = std::sqrt(fx * fx + fy * fy);
                const double t = std::clamp((0.24 - dist) * 14.0, 0.0, 1.0);
                c.r = clampByte(248.0 * (1.0 - t) + 230.0 * t);
                c.g = clampByte(246.0 * (1.0 - t) + 92.0 * t);
                c.b = clampByte(242.0 * (1.0 - t) + 76.0 * t);
                break;
            }
            }

            tex.setPixel(x, y, c);
        }
    }

    return tex;
}

} // namespace golden
